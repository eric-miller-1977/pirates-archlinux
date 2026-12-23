# Аудит использования String и WideString перед Unicode-миграцией

## Метаданные аудита

| Поле | Значение |
|---|---|
| Репозиторий | knightofflamingsword-beep/pirates-archlinux |
| Проверенный upstream main | d8ce9db8064ca4d7199d87da8f7e764f2db26c4f |
| Дата фиксации исходной ревизии | 23 декабря 2026 г. |
| Основная область | src/**/*.h, src/**/*.cpp |
| Результат | Исследовательский документ; production-код, тесты, API и ресурсы не изменялись |

Все ссылки на строки исходников относятся к указанному SHA, а не к будущему состоянию main. Номера строк даны как ориентиры для просмотра исходника.

## 1. Краткое резюме

В проекте нет единого контракта «строка = Unicode-текст». Под одним названием используются несколько существенно разных сущностей:

1. **String** — управляемый буфер элементов char. Его длина, ёмкость, индексы и большинство операций измеряются в байтах. Сама структура не хранит сведения о кодировке. На основных игровых текстовых путях это legacy-байты Windows-1251, но в отдельных местах в String могут попадать ASCII, UTF-8-байты, пути, ключи, сериализованные данные или произвольные технические значения.
2. **WideString** — тот же шаблонный контейнер для wchar_t. В целевой Windows ABI и Linux-сборке проекта wchar_t имеет 16 бит, поэтому длина и индексы WideString измеряются 16-битными элементами (UTF-16 code units), а не байтами, Unicode code points или графемами.
3. **Внешние текстовые данные** имеют смешанные кодировки. В runtime Russian resources используется CP1251; редакторский каталог локализации — UTF-8; TextFileStream ориентируется на BOM и для UTF-16 использует WideString; часть CRT-преобразований сужает wide-текст к legacy-кодовой странице.
4. **Шрифтовый runtime** не декодирует UTF-8. FFont проходит по узкой строке как по массиву char и ищет глиф для каждого байта. Список ключей глифов в .fnt хранится в wide-буфере и сериализуется с sizeof(wchar_t).
5. **Пути, resource IDs, archive names, token names и hash keys** часто тоже представлены String, но являются непрозрачными байтовыми идентификаторами. Их нельзя без отдельного контракта перекодировать как пользовательский текст.
6. **Сохранения и бинарные UI-ресурсы** сохраняют длину и содержимое String в байтовом виде. Автоматическое изменение единиц длины или преобразование уже записанных строк повредит совместимость.

Главный вывод: безопасная миграция не сводится к замене String на std::string, а WideString на std::wstring. Сначала необходимо ввести явные контракты для legacy byte strings, UTF-8 text, UTF-16 API buffers, путей и сериализованных данных; затем менять компоненты с учётом зависимостей.

### Основные выводы по уровню риска

- **Критический риск:** BasicString/String API как общий фундамент; AssetIndex и идентичность ресурсов; бинарные save-data; FxText и .fnt; FFont text-layout/glyph lookup.
- **Высокий риск:** локализация/StringTable/TextFormatter; TextFileStream и INI/CSV; текстовый ввод; переносы и Pedia; Windows/Linux CRT compatibility.
- **Ограниченно затрагиваемые области:** crash diagnostics уже имеют отдельный путь wide → UTF-8; многие audio cue names, command names и конфигурационные токены являются ASCII/техническими идентификаторами и могут остаться byte-oriented при условии явного контракта.

## 2. Текущая архитектура String / WideString

### 2.1. Общая структура BasicString<T>

Реализация находится в src/core/String.h и src/core/String.cpp.

В String.h объявлен заголовок блока:

- struct string содержит два int: capacity и length (String.h:11–15).
- m_chars указывает на массив T, перед которым в памяти расположен заголовок блока (String.h:30–34, 60–67).
- Для обычного блока выделяется заголовок плюс (capacity + 1) элементов T; дополнительный элемент нужен для завершающего нуля.
- Каждый экземпляр, которому не выделен собственный блок, указывает на общий EmptyStringBlock. В нём заголовок и пустые символы размещены в одном объекте (String.h:18–24). Пустой блок общий и не освобождается деструктором.
- Деструктор освобождает только собственный блок и возвращает m_chars к общему пустому буферу (String.h:38–43).

Шаблон BasicString<T> задаёт одно и то же хранилище для разных типов элементов:

| Тип | T | Единица длины/индекса | Типичный смысл в проекте |
|---|---|---|---|
| String | char | Один байт | CP1251 runtime-текст, ASCII identifiers, paths, binary byte payloads |
| WideString | wchar_t | Один wchar_t element; в ABI проекта — 16 бит | UTF-16 code unit, wide CRT / Windows API adapter |

String не содержит поля encoding. Положить UTF-8-байты в String технически можно, но это не превращает его операции в UTF-8-операции.

### 2.2. Память, длина и терминатор

- length хранится в заголовке как количество элементов T.
- capacity также хранится как количество элементов T, доступных под содержимое; место под завершающий ноль выделяется отдельно.
- Для String элемент T занимает один байт.
- Для WideString в целевой конфигурации элемент T занимает два байта; копирование и выделение используют sizeof(T).
- Для непустой строки ожидается завершающий ноль по индексу m_chars[Length()].
- Пустые строки используют общий буфер, поэтому равенство m_chars общему адресу не означает владение выделенной памятью.

Reallocate вычисляет байтовый размер через (capacity + 1) * sizeof(T) плюс заголовок, копирует (oldLength + 1) * sizeof(T) (String.cpp:839–857). Таким образом, длина — не байтовый размер блока, а количество элементов; байтовый размер вычисляется отдельно.

### 2.3. Копирование и изменение

Копирующий конструктор и оператор присваивания вызывают Assign с Length() исходной строки (String.h:34–36, 49–52). Это копирование содержимого в свой буфер, а не разделяемое владение данными. Конкатенация через operator+= вызывает Append; свободные operator+ для String принимают const char*, String и char и возвращают новый String, копируя byte ranges (String.cpp:1120–1230). У WideString отдельного набора свободных operator+ в этом файле нет.

Assign и Append используют memmove с размером count * sizeof(T), а после Assign ставят завершающий ноль (String.h:95–118). Это корректно для элементов T как единиц памяти, но никакой проверки границ UTF-8-последовательностей здесь нет.

SetLength:
- принимает количество элементов T;
- при положительном значении при необходимости расширяет буфер и меняет length;
- при нуле очищает строку;
- отрицательное значение игнорируется (String.h:70–84; String.cpp:861–864).
- Само увеличение SetLength не заполняет новые элементы осмысленными данными и не является операцией декодирования; вызывающий код должен записать содержимое и корректно завершить буфер.

GetBuffer(minLength) принимает минимальное количество элементов T, расширяет capacity при необходимости и возвращает T*. При расширении временно устанавливает length в minLength, затем восстанавливает прежнюю длину, чтобы оставить буфер пригодным для записи (String.h:126–134). Возвращённая область может содержать неинициализированные данные; вызывающий код должен заполнить её.

ReleaseBuffer:
- без аргумента определяет length через TextLength: strlen для char либо wcslen для wchar_t;
- с явным аргументом принимает число элементов T и устанавливает length; терминатор явно записывается только при положительном length. Для нулевой длины ReleaseBuffer не делает отдельной записи нуля (String.h:136–144; TextLength — String.h:247–248).
- Это не количество байтов для WideString, хотя байтовый размер будет length * sizeof(wchar_t).

Unlock поддерживает специальное состояние буфера с отрицательной capacity: запоминает длину, при ненулевой длине записывает NUL в первый элемент, временно сбрасывает length в 0 и восстанавливает старое значение length (String.h:149–156). Сам знак capacity этот метод не меняет. Это внутренний механизм состояния буфера, а не операция с кодировкой.

### 2.4. Общие операции над элементами

Mid, Left, Right, Delete, Insert, Replace, Find и прочие индексные операции работают в координатах массива T. Для String эти координаты — байтовые offsets. В частности:

- Mid(first, count) ограничивает диапазон по Length и копирует count элементов (String.cpp:81–103).
- String::Delete(index, count) сдвигает остаток через memmove и возвращает новую Length; эта out-of-line реализация явно инстанцирована только для String (String.cpp:248–265, 1230–1267).
- String::Insert возвращает новую Length; его index и количество вставляемых char — байтовые offsets. Методы Insert имеют char/C-string signature и относятся к String (String.cpp:282–307).
- Find/FindOneOf/ReverseFind объявлены с char/C-string параметрами и работают с String; возвращают byte index либо -1, используя strchr, strstr, strpbrk, strrchr (String.h:204–244). WideString overloads для этих операций здесь не определены.
- Find(const char*) возвращает адресную разницу в байтах; поскольку T здесь char, это совпадает с индексом String, но не с индексом Unicode code point.
- Replace и EraseAll используют strlen, strstr и байтовые длины совпадений (String.cpp:265–307, 338–390).
- WordWrap и FindWord проверяют char-элементы, пробелы, пунктуацию и границы слов по байтовым индексам (String.cpp:393–500).

У WideString общий шаблонный контейнер, но специализированные текстовые методы несимметричны: есть wide Format/FormatV, AssignNarrow и TrimStart/TrimEnd с wchar_t-набором. Значительная часть богатого API в заголовке ориентирована на String и принимает char* (String.h:159–198, 291–322). Список явных инстанцирований в конце String.cpp включает для WideString базовые операции памяти, Mid, форматирование и narrow/wide conversion, но не весь набор операций String. В частности, explicit instantiation для operator==/operator!= в этом списке есть только для String. Нельзя считать, что Delete/Insert/Find/Replace/WordWrap и прочие char-oriented методы автоматически доступны WideString с тем же поведением.

## 3. Семантика публичных методов и единицы измерения

Главное правило: число, возвращаемое методом, нужно читать по реализации и параметрам, а не по названию. Для BasicString<T> «элемент» означает char для String и wchar_t для WideString.

| Метод / группа | Фактический контракт | Единица |
|---|---|---|
| Header() | Возвращает указатель на metadata header блока строки | string* |
| Length() | Сохранённое число элементов до терминатора | int, элементы T |
| Capacity() | Число доступных элементов содержимого, без дополнительного терминатора | int, элементы T |
| Reallocate(n) | Перевыделяет блок на заданную ёмкость | n — элементы T; return void |
| SetLengthInline(n) | Внутренняя inline-реализация установки length | n — элементы T; return void |
| Clear() / ClearOutOfLine() | Делает строку пустой; сохраняет/переиспользует block | return void |
| Free() | Освобождает owned block и возвращает строку на общий empty buffer | return void |
| Unlock() | При отрицательной capacity записывает NUL в первый элемент, временно сбрасывает length в 0 и восстанавливает прежнее значение length; capacity не меняется | return void |
| SetLength(n) | Устанавливает логическую длину; при положительном n расширяет ёмкость | return void; n — элементы T |
| GetBuffer(n) | Выдаёт writable buffer как минимум на n элементов | Возвращает T*; n — элементы T |
| ReleaseBuffer() | Вычисляет длину через strlen/wcslen | return void; length — элементы T |
| ReleaseBuffer(n) | Устанавливает явно указанную длину; при n > 0 записывает терминатор в m_chars[n] | return void; n — элементы T |
| Assign(src, n) | Копирует n элементов; размер memcpy/memmove — n * sizeof(T) | Элементы T; return void |
| AssignSub(src, start, count) | Копирует диапазон исходного массива | start/count — элементы T; return void |
| Append(src, n) | Добавляет n элементов | Элементы T; return void |
| AppendChar(c) | Добавляет один ненулевой элемент | Один элемент T; возвращает BasicString& |
| operator=(...) | Присваивает deep copy строки или C-string | Возвращает BasicString& |
| operator+=(...) | Добавляет строку/C-string | Возвращает BasicString& |
| operator== / operator!= | Сравнивают содержимое через type-specific StringTextCompare | bool; для String — strcmp; сравнение байтовое, не Unicode collation. Wide body использует wcscmp, но явная инстанциация внизу файла показана только для String |
| Mid(first, count) | Создаёт подстроку по индексу и длине; явно инстанцирован для String и WideString | Возвращает BasicString<T>; позиции — элементы T |
| Left(count), Right(count) | Convenience wrappers над Mid; Left явно инстанцирован для String | Возвращает BasicString<T>; позиции в элементах T там, где метод инстанцирован |
| String::Delete(index, count) | Удаляет диапазон; возвращает новую Length | int; byte elements String; out-of-line instance только для String |
| String::Insert(index, value) | Вставляет один char или C-строку; возвращает новую Length | int; byte elements String |
| Find / FindOneOf / ReverseFind | Char/C-string поиск; возвращают byte index или -1 | int; только String, wide overloads отсутствуют |
| String::Count(c, start) | Возвращает число совпадений одного байта | int; только String; count, не позиция |
| String::Replace(...) | Возвращает количество замен char/byte fragments | int; только String; count совпадений |
| String::EraseAll(text) | Удаляет совпадения; возвращает итоговую Length | int; только String; byte length |
| String::WordWrap(width) | Переносит по байтовым пробелам; возвращает количество строк | int; только String; count строк; width — bytes |
| String::FindWord(word, start) | Возвращает байтовый индекс слова с проверкой соседних байтов | int; только String; byte index или -1 |
| TextLength(char*) | strlen | int; bytes / элементы char |
| TextLength(wchar_t*) | wcslen | int; элементы wchar_t |
| EmptyChars() | Возвращает адрес общего пустого буфера | Указатель T* |
| CapacityFor(length) | Округляет физический размер буфера до 32-байтовых блоков и возвращает capacity в элементах T | Внутри — байты; результат — элементы T; возвращает int |
| Format / FormatV | Форматирует narrow/wide CRT-строку в соответствующий буфер | return void; итоговая Length — элементы T; аргументы зависят от CRT specifier |
| InitFormat | Форматирует в заново принятую область; не освобождает прежний блок перед заменой m_chars | Возвращает BasicString&; контракт — инициализация нового объекта/буфера |
| AssignChar(c) | Присваивает один char (пусто для NUL) | Возвращает String& |
| AssignWide | Переводит wchar_t-последовательность в String через форматирование %S | Range overload — return void; whole-string overload — String&; вход/выход в elements/bytes |
| AssignNarrow | Переводит char-последовательность в WideString через форматирование %S | Range overload — return void; whole-string overload — WideString&; вход/выход в bytes/elements |
| Tokenize(pos, separator) | Возвращает сегмент до разделителя; обновляет *pos на следующий сегмент или -1 | Байтовые позиции String; возвращает String |
| Between(pos, open, close) | Возвращает текст между delimiters; обновляет *pos | Байтовые позиции String; возвращает String |
| Extension() | Возвращает расширение с точкой или пустую String | String; byte substring |
| TrimStart / TrimEnd / Trim | Обрезают набор char-байтов либо wchar_t-элементов в специализированных wide-методах | Элементы T; return void |
| CollapseRuns(c) | Сжимает последовательности одинаковых байтов до одного | int; число удалённых байтов |
| Unescape() | На месте преобразует C-style escape sequences | return void; байтовая String |
| ParseInt(radix) | Разбирает целое число по байтовым цифрам/буквам | int; numeric value |
| String::Encrypt / Decrypt | Сдвигают каждый байт на единицу с циклической обработкой 0xFF/0x01 | return void; только String; bytes |

ReverseFind реализован через временную запись нулевого байта в заданной позиции, затем вызов strrchr и восстановление прежнего байта (String.h:231–244). Это поиск в байтовом префиксе, а не Unicode reverse search.

CapacityFor учитывает sizeof(T) при округлении до блока в 32 байта (String.h:247–263). Его результат нельзя сравнивать с размером в байтах без отдельного умножения на sizeof(T).

InitFormat в String.cpp:61–68 явно устанавливает m_chars на EmptyChars перед форматированием; прежний собственный блок при этом не освобождается. Это не эквивалент обычного безопасного замещения уже владеющей памятью строки. В местах применения нужно сохранить контракт инициализации.

### Форматирование и преобразования

String::FormatV анализирует narrow формат, оценивает верхнюю границу, получает буфер и вызывает vsprintf (String.cpp:506–662). Для %s берётся strlen; для wide-аргументов применяется wcslen. Это CRT-formatting, не форматирование по Unicode-графемам.

WideString::FormatV анализирует wide формат и вызывает vswprintf. Комментарий в реализации прямо указывает: narrow-аргументы используют Windows-1251, а числовое форматирование выполняется в locale C (String.cpp:866–1110). На Linux соответствующая семантика реализована в winshim, а не в стандартной glibc wide CRT.

AssignWide и AssignNarrow — не нейтральные «переводы в Unicode»:
- String::AssignWide делает WideString из входного диапазона, форматирует его через %S в narrow String и копирует байты (String.cpp:71–78, 774–780).
- WideString::AssignNarrow оборачивает narrow часть в String и форматирует её через L"%S" (String.cpp:866–875 и специализированная реализация ниже по файлу).
- Реальная кодовая страница для этих путей зависит от Windows CRT либо от явного Linux winshim mapping.

## 4. Карта использования по подсистемам

Ниже — значимые подтверждённые места. Это карта контрактов, а не перечень каждого упоминания слова String.

| Подсистема | Основные файлы | Используемые типы и операции | Зависимость / риск |
|---|---|---|---|
| Базовые строки | src/core/String.h, src/core/String.cpp | BasicString<T>, память, длина, индексы, копирование, форматирование, trims, поиск, Replace, WordWrap | Общий фундамент; byte semantics у String встроена в API. Критический |
| Текстовые потоки | src/core/TextFile.h/.cpp | String, WideString, BOM, ReadLine*, ReadChar*, Write*, m_readPos | Смешивает byte offsets и UTF-16 code units; BOM-детектор не является полноценным charset decoder. Высокий |
| Локализация | src/core/StringTable.h/.cpp, src/core/TextFormat.h/.cpp | UTF-8 TSV, std::string, Utf8ToCp1251, String, byte hash, tokens/placeholders | Переводит каталог в CP1251 до legacy render path; hash зависит от исходных байтов. Высокий |
| INI / конфигурация | src/core/IniFile.h/.cpp | String, TextFileStream, Trim, Find, Mid, atoi/atof, _stricmp, Encrypt/Decrypt | Текст и ключи разбираются по ASCII-разделителям и байтам; .pse преобразуется побайтно. Высокий |
| CSV и табличные данные | src/core/CsvTable.h/.cpp | String** grid, char delimiters, strcmp | Комма/кавычки/переводы строк разбираются байтовым парсером; назначение отдельных cell зависит от потребителя. Средний/высокий |
| Файлы и пути | src/core/FileStream.h/.cpp | String m_path, CreateFileA, GetCurrentDirectoryA, OpenWide, PathToBackslashes | ANSI paths и CRT wide-to-narrow bridge. Высокий |
| Индекс ресурсов и архивы | src/core/AssetIndex.h/.cpp | String names/paths/container, _strlwr/_strupr, slash conversion, CRC per byte, archive names | Имена и hash являются частью поиска ресурсов и индекса архивов. Критический |
| Текст/имена игры | src/game/NameTables.cpp, src/game/SaveGame.cpp, src/game/NameKeyboard.cpp | String NameRecord.text, parsing comma/flags, save/load length + bytes | Runtime names — CP1251; сохранения сериализуют длину и текст как байты. Критический для save compatibility |
| UI-текст и бинарные виджеты | src/ui/FxText.h/.cpp, src/ui/FxInputWidgets.h/.cpp | String m_text, strcmp, prefix copy, serialized byte length, cursor | Индексы по байтам; FxText бинарно сохраняет String.Length() байтов. Критический |
| Шрифты и геометрия текста | src/ui/FFont.h/.cpp | narrow char text, unsigned char glyph lookup, WideString font glyph set, .fnt binary | Рендерер рисует по одному char byte; перенос также байтовый. .fnt содержит wide glyph keys. Критический |
| Переносы/сокращение текста | src/core/TextWrap.h/.cpp, src/core/String.cpp | Find, Mid, Delete, WordWrap, ellipsis byte 0x85 | Операции могут разделять UTF-8 sequence. Высокий |
| Pedia | src/pedia/PediaIndex.cpp, PediaPages.cpp, PediaScreen.cpp, PediaText.cpp | String lines/titles/links, tag parsing, isalpha/toupper, char offsets, text measure | Смешивает пользовательский текст, однобайтовые topic letters и markup/tokens. Высокий |
| Меню и игровой UI | src/menu/NewGame.cpp, LoadSaveMenu.cpp, OptionsMenu.cpp, MainMenu.cpp; src/ui/MapScreen.cpp, MessageBox.cpp, LogScreen.cpp; src/sailing/OverworldHud.cpp | String labels, names, descriptions, save names, paths, filters; m_chars -> DrawHudText | Смешанная семантика: пользовательские надписи плюс IDs/paths. От среднего до высокого |
| Платформенная интеграция | src/platform/Application.cpp, WinMain.cpp, FileVersion.cpp, CrashHandler.cpp | ANSI Windows APIs, WideString path, wchar_t paths, UTF-8 diagnostic bridge | Большая часть путей ещё ANSI; crash reporter имеет отдельный UTF-8 conversion path. Высокий на пути/ABI |
| Audio и media | src/audio/AudioManager.cpp, SharedSoundData.cpp, SoundNames.cpp; src/platform/MovieAndGamepad.cpp | String file/cue/driver names, std::list<std::string> log, subtitle strings | Большинство имён — технические ключи; субтитры — отображаемый текст; нужны раздельные контракты. Средний/высокий |
| Команды и ввод | src/input/Input.cpp, src/cheats/CheatCommands.cpp | char key names, strcmp/stricmp/tolower/isalnum, command tokens | ASCII command grammar и одиночные key bytes; не общий Unicode input path. Средний |
| Terrain / scene / renderer | src/terrain/Terrain.cpp, LandscapeConfig.cpp, src/render/SceneModel.cpp, ModelParts.cpp, HudDraw.cpp и др. | String for asset paths, shader names, node names, configuration labels; sprintf/strstr/strcmp | В основном технические идентификаторы и paths, отдельные status/error strings. Средний; asset path portions критичны |
| Crash diagnostics | src/platform/CrashHandler.cpp | wchar_t Windows paths, WideCharToMultiByte(CP_UTF8), narrow report buffer | Отдельный, локальный UTF-8 output path; не доказывает поддержку UTF-8 в игровом UI. Низкий/средний |
| Linux/Windows compatibility | linux/winshim/crt.cpp, linux/winshim/winshim.h, linux/compat/pirates_crt.h, linux/CMakeLists.txt | CP1251 table, custom wide CRT, format conversions, -fshort-wchar | Закрепляет legacy Windows CRT semantics на Linux. Высокий |
| Localization tools | tools/localization/*.py, localization/ru/* | Python str, UTF-8 TSV, CP1251 encoded runtime resources, font glyph checks | Внутри Python Unicode, но экспортный контракт CP1251 сохраняется. Низкий для Python; высокий на границе runtime |

### 4.1. Примеры назначений внутри одного String-типа

- Пользовательский текст: NameRecord.text, названия городов/кораблей/пиратов, subtitles, Pedia body text, сообщения UI.
- Ключи/идентификаторы: TextFormatter variable names и __NUM/__STR/__CHAR tokens; cue names; shader/node names; command words; FxCheckBox RTTI names.
- Пути/имена ресурсов: AssetEntry.name/path/container, texture/model names, .fnt names, save slots, movie paths.
- Числовые/технические значения: formatted percentages, dates, version strings, counters, credits amounts, ini scalar values.
- Бинарные/сериализованные данные: FxText string payload; SaveGame NameRecord payload; STBL record payload; FNT glyph key table. Не всякое char* в бинарном ресурсе означает текст.
- Системные данные: command line, ANSI Windows API results, environment/locale, crash diagnostics.

Неоднозначные поля: некоторые имена аудиодрайверов и save slot labels показываются пользователю, но одновременно используются как внутренние ключи/пути. Их нужно разделить по роли до миграции, а не присваивать категории по имени переменной.

## 5. Классификация назначения строк

| Категория | Примеры | Где обнаружено | Предварительная стратегия |
|---|---|---|---|
| Игровой пользовательский текст | Имена, описания, сообщения, subtitles, Pedia articles | NameTables, TextFormat, MovieAndGamepad, Pedia, menu/UI | В будущем хранить/передавать в явном Unicode text contract |
| Интерфейс | HUD, меню, подсказки, кнопки, message boxes | FFont, FxText, HudDraw, FxInputWidgets, MapScreen | Требует Unicode-aware shaping/glyph/layout и input |
| Локализация | Переводы, string catalogue, tokens, source hashes | StringTable, TextFormat, tools/localization | Сохранить хеш- и placeholder-контракт либо явно версионировать |
| Пути и ресурсы | Asset paths, FPK names, texture/model/font names | AssetIndex, FileStream, renderer, terrain, scene | Отделить от текста; определить платформенный path encoding |
| Идентификаторы | Variable names, shader/node names, cue names, RTTI names | TextFormat, audio, SceneModel, UI | Обычно оставить ограниченный ASCII/byte grammar |
| Числовые и технические данные | Числа из INI, dates, formatted values, version | IniFile, String::Format, FileVersion, menus | Разделить числовое форматирование и locale от текста |
| Бинарные/сериализованные данные | Save strings, STBL entries, FxText, .fnt | SaveGame, StringTable, FxText, FFont | Не менять wire format без адаптера/версии |
| Системная интеграция | Windows paths, command line, crash log, CRT locale | platform, winshim, FileStream | Ввести явные адаптеры на границах платформы |

Категории могут пересекаться. Например, имя корабля — display text в интерфейсе, но может попадать в save payload; имя файла сохранения является user-selected label и одновременно path component. В архитектуре это должны быть разные значения или разные адаптеры, даже если сегодня они одинаково представлены String.

## 6. Зависимости от байтовой семантики

### 6.1. Индексация и длины

Главная точка риска — непосредственная индексация m_chars и использование Length() как количества «символов».

Примеры:
- src/core/String.h:66–67 определяет Length/Capacity как заголовочные числа элементов; для String элемент — char byte.
- src/core/String.cpp:248–307: Delete/Insert перемещают байтовые диапазоны; Replace измеряет совпадение через strlen.
- src/core/TextFormat.cpp:561–566: хеш перевода вычисляется проходом по каждому char byte.
- src/core/AssetIndex.cpp:89–98: нормализованное имя ресурса хешируется проходом по каждому unsigned byte.
- src/ui/FxText.cpp:83–85: GetTextWidth(count) создаёт prefix длиной count байтов.
- src/ui/FxInputWidgets.h:146–158: длина edit-box текста вычисляется strlen; cursor хранится как число элементов перед курсором.
- src/menu/NewGame.cpp:513–535, 589–607: TrimNameToFit удаляет последний byte через Delete; backspace делает Left(Length()-1).
- src/ui/FFont.cpp:340–440, 480–560, 708–780: text loops проходят char bytes.

### 6.2. Операции, способные разрезать UTF-8

При переводе текущего String payload в UTF-8 следующие операции небезопасны без изменения контракта:

- Mid, Left, Right, Delete, Insert: диапазон по байтовым индексам. Для двух-/трёх-/четырёхбайтового UTF-8 символа индекс может указывать внутрь sequence.
- TrimStart, TrimEnd, CollapseRuns, Replace, EraseAll: сравнивают char byte и могут удалить часть multi-byte sequence, если заданный набор байтов пересекает её или если truncation/обрезание происходит по байтовой границе.
- WordWrap, WrapText, TruncateTextToLine, TruncateTextToWidth: считают позиции и ширину по байтам; поиск пробела как ASCII delimiter сам по себе допустим для UTF-8, но line break/truncation offsets должны быть boundaries. Сейчас они ими не являются.
- Find, FindOneOf, ReverseFind, FindWord: возвращают байтовые позиции. Поиск ASCII-разделителя в корректной UTF-8 последовательности обычно найдёт только отдельный ASCII byte, но возвращённый индекс остаётся байтовым offset и не является номером code point.
- Count, циклы i < Length() и m_chars[i]: считают байты; на UTF-8 строке один видимый символ может учитываться несколько раз.
- strlen, strncpy, strcpy, strcat, memcpy, memmove: сами по себе работают с байтами. Копирование целого заранее известного UTF-8 byte span безопасно, но ограничение по произвольной byte length может оставить невалидный хвост.
- ctype (isalnum, isalpha, isspace, tolower, toupper, isprint): классифицирует отдельный byte согласно текущей C locale. Это не Unicode property/case mapping и не работает с последовательностью UTF-8 как с одним символом.
- strcmp / _stricmp: byte comparison и CRT case-insensitive comparison, не Unicode collation, не canonical normalization и не полный Unicode case fold.

strcmp, копирование целого String, добавление целого UTF-8 fragment и поиск ASCII punctuation могут быть приемлемы для UTF-8 при наличии явного encoding contract. Они не делают индексные и текстовые операции Unicode-aware.

### 6.3. Переносы и форматирование

- String::WordWrap использует \t, ' ', '\n' и punctuation bytes (String.cpp:393–455). Его width — число byte elements, а не отображаемая ширина в glyphs.
- TextWrap.cpp переиспользует String operations; truncation может разрезать последний UTF-8 byte sequence. Эллипсис задаётся legacy byte 0x85, CP1251 ellipsis, не UTF-8 ellipsis.
- FFont WrapText обрезает и копирует фрагменты через strncpy/strcpy и byte offsets (FFont.cpp:480–560).
- CRT Format/FormatV: width/precision/strlen для narrow string аргументов связаны с byte representation. %S/%s для wide/narrow зависит от Microsoft CRT dialect и winshim.
- TextFormatter смешивает текстовые значения с ASCII syntax tokens; syntax parsing может оставаться byte-oriented, но переводы и значения аргументов должны иметь чёткие кодировочные границы.

### 6.4. Терминаторы и произвольные байты

String в основном используется как C-string с NUL terminator. Поэтому:
- Assign(src, count) физически может скопировать NUL внутрь count-based buffer, но strlen/strcmp/форматирование и прочие CRT string APIs воспринимают первый такой байт как конец строки; это не надёжный binary blob container;
- бинарные данные с возможным NUL не должны передаваться как обычный String без отдельной длины/контракта;
- Encrypt/Decrypt обрабатывают bytes, а не Unicode characters;
- Assign может копировать заданное число байтов, но другие API могут продолжить считать строку до первого NUL.

### 6.5. Преобразование регистра и locale

- В String.cpp narrow trim/case logic использует CRT классификаторы и toupper; вызовы ограничивают аргументы диапазоном char и часто приводят к unsigned char.
- TextFormatter вызывает setlocale(LC_CTYPE, "") не на Linux; комментарий рядом с TextFormat.cpp:50–59 объясняет, что Linux сохраняет C locale: при турецкой/азербайджанской locale case-insensitive сравнение I/i могло бы изменить поведение, а high UTF-8 bytes в C locale не считаются буквами.
- AssetIndex вызывает _strlwr/_strupr для resource names. Это legacy byte case transform, не Unicode path casefold; изменение его поведения меняет hash/lookup.
- LocaleSwitch сохраняет и меняет setlocale category (String.cpp:1118–1145). setlocale — состояние CRT процесса, поэтому параллельные операции с разными locale требуют отдельного архитектурного решения.

## 7. Карта преобразований кодировок

### 7.1. Подтверждённые пути

| Источник | Преобразование | Получатель | Вывод |
|---|---|---|---|
| UTF-8 Russian strings.tsv | StringTable::ParseTsv → Utf8ToCp1251 | std::string translation → String | Явное UTF-8 decode и CP1251 encode, не UTF-8 runtime |
| Legacy STBL narrow entry | ReadEntry reads payload bytes | String | Данные копируются как byte payload, без общего Unicode decoder |
| Legacy STBL wide entry | ReadEntry → WideString → String::AssignWide | String | Wide code units сужаются через CRT mapping |
| Runtime narrow text file | TextFileStream BOM detection → m_text | String | Байты сохраняются как есть; no-BOM charset не определяется |
| Runtime UTF-16 text file | TextFileStream → m_wideText | WideString | Хранение 16-bit units; ReadLineNarrow/consumer may narrow later |
| Wide line → narrow consumer | String::AssignWide / %S | String | Windows CRT code page или explicit Linux CP1251 shim |
| String → wide CRT text | WideString::AssignNarrow / %S | WideString | На Linux narrow bytes mapped as CP1251 |
| FNT resource | count + wide chars + dimensions + glyph metrics | wchar_t glyph key buffer / FontGlyphMap | Binary 16-bit glyph key contract |
| UTF-16 path on AssetStream | AssignWide | String path → narrow Open | CRT CP1251/codepage down-conversion; not wide filesystem API |
| UTF-16 path on FileStream | sprintf("%S") | char path → CreateFileA | ANSI CRT conversion |
| Windows crash path | WideCharToMultiByte(CP_UTF8) | char UTF-8 crash report | Explicit UTF-8 conversion, isolated diagnostics path |
| UTF-8 catalogue tooling | Python decode UTF-8 → encode CP1251 | Runtime loose files | Build-time conversion is explicit and validated |
| GOG text resources | Python checks UTF-8 BOM else Windows-1252 | Python str | Tool-side import policy, not direct proof of game runtime UTF-8 |

### 7.2. TextFileStream BOM handling

Функция DetectEncoding в src/core/TextFile.cpp:91–116 определяет режим по BOM:

- EF BB BF: в PIRATES_BUGFIX build считает файл narrow и пропускает 3 BOM bytes. В старом behavior BOM мог трактоваться как wide.
- FF FE и FE FF: устанавливает wide flag и пропускает 2 bytes.
- 00 00 FE FF: устанавливает wide flag и пропускает 4 bytes, но последующее чтение всё равно интерпретирует данные как массив wchar_t 16-bit units.
- Без распознанного BOM: narrow mode, offset 0. То есть BOM-less UTF-8 не декодируется и не отличим от CP1251/других однобайтовых данных.

Ограничения, непосредственно видимые в коде:
- UTF-8 BOM лишь выбирает narrow buffer; LoadText сохраняет UTF-8 bytes, не декодируя их.
- UTF-16LE читается в wide buffer как последовательность 16-bit units.
- UTF-16BE тоже помечается wide, но в просмотренном пути не обнаружено byte swap перед чтением wchar_t. На little-endian target это не полноценное декодирование BE.
- UTF-32BE BOM отмечается как wide, но payload всё равно загружается по два байта на wchar_t. UTF-32 decoder отсутствует.
- UTF-32LE с FF FE 00 00 попадает в UTF-16LE branch раньше отдельной UTF-32 обработки. Это отдельно охарактеризовано тестом.
- tests/test_text_encoding.py:157–173 фиксирует текущие BOM branches; :727–769, :795–868 подтверждает, что UTF-8 после LoadText остаётся byte sequence и ReadChar возвращает отдельные bytes.

### 7.3. CP1251 и локализационные инструменты

На runtime пути Russian localization применяется CP1251:
- tools/localization/export_string_catalog.py читает legacy STBL values как CP1251 и пишет UTF-8 catalogue.
- tools/localization/build_overlay.py читает UTF-8 catalogue и кодирует runtime loose resources в CP1251.
- tools/localization/validate_string_catalog.py валидирует UTF-8 TSV, но дополнительно требует кодируемости переводов в CP1251 и присутствия glyphs в bitmap fonts.
- tools/localization/test_runtime_text_encoding.py проверяет, что runtime resource files не являются UTF-8, декодируются как CP1251 и используют символы, покрытые Russian fonts.
- src/core/StringTable.cpp:99–190 содержит явный converter UTF-8 → CP1251. Непредставимые значения отвергаются; special-case mapping включает нормализацию Ё/ё и замену некоторых dash characters.
- LoadCatalogue сохраняет translation payload как std::string с CP1251 bytes; Lookup передаёт эти bytes в String.

Следовательно, UTF-8 catalogue — это формат источника/редактирования. Он не означает, что downstream TextFormatter или FFont получают UTF-8.

## 8. Использование WideString и wchar_t

### 8.1. Контракт размера wchar_t

- Windows wchar_t имеет 16 бит.
- Linux target проекта задаёт -fshort-wchar в linux/CMakeLists.txt:50.
- linux/compat/pirates_crt.h:53–84 прямо говорит, что wide characters здесь — Windows 16-bit values; обычные glibc wide functions не подходят, поэтому объявлены PiratesWcslen, PiratesWcscpy, PiratesWcscat, PiratesWcscmp и другие wide CRT wrappers, а также Microsoft-style formatters.
- linux/winshim/crt.cpp:527–565 содержит CP1251 high-byte mapping; :568+ реализует функции для 16-bit wide arrays.
- tests/test_string_wide_16.py компилирует production String.cpp с -fshort-wchar и проверяет sizeof(wchar_t) == 2.

На этом ABI WideString length — число UTF-16 code units. Неплоскостной Unicode code point (выше U+FFFF) представлен surrogate pair и занимает два элемента. Графемный кластер может занимать несколько code points/code units. WideString API не считает ни то, ни другое.

### 8.2. Компоненты, использующие wide strings

| Компонент | Назначение | Где создаётся/заполняется | Сужение / внешний API | Риск |
|---|---|---|---|---|
| BasicString<wchar_t> / WideString | Буфер для wide CRT и text streams | String.h/.cpp, default/copy/Format/AssignNarrow | AssignWide to String; CRT %S | Высокий |
| TextFileStream | Чтение/запись UTF-16-like text | LoadText into m_wideText; ReadLineWide/ReadWideChar | ReadLineNarrow / WriteLine use AssignWide/AssignNarrow | Высокий |
| StringTable STBL | Legacy wide STBL records | ReadEntry into temporary WideString | AssignWide into String output | Высокий |
| FFont | Glyph character list in .fnt and CreateFromImage | Load reads count*sizeof(wchar_t); ReadGlyphs takes wchar_t* | Text render path later uses narrow char bytes and GetGlyph(unsigned char) | Критический |
| FileStream / AssetStream | Wide path entry points | OpenWide(path) | AssignWide or %S → narrow path | Высокий |
| Application | Saving shortcut via IPersistFile | String path → WideString.AssignNarrow | IPersistFile::Save(widePath) | Средний/высокий |
| CrashHandler | Windows module/exe paths | GetModuleFileNameW, GetFileVersionInfoW, VerQueryValueW | WideCharToMultiByte(CP_UTF8) to diagnostic buffer | Низкий/средний |
| Linux winshim | Compatibility with Windows wchar/CRT | Explicit 16-bit functions and CP1251 tables | Narrow/wide Microsoft CRT emulation | Высокий |

### 8.3. Windows / Linux differences

На Windows код может использовать системный CRT и ANSI/Wide Windows API. Переход через %S, CreateFileA, FindFirstFileA, GetCurrentDirectoryA привязывает результат к legacy ANSI code page.

На Linux проект не использует native 32-bit wchar_t semantics: сборка принудительно задаёт short wchar и реализует совместимые wide CRT helpers самостоятельно. Narrow↔wide conversions используют explicit CP1251 mapping. Замена этих функций стандартными std::wstring, libc wcstombs или glibc wcs* без проверки ABI будет некорректной.

src/platform/CrashHandler.cpp:83–89 — отдельный удачный пример явного UTF-16 → UTF-8 conversion через WideCharToMultiByte(CP_UTF8). Это ограниченный путь логирования, а не общий string conversion API.

### 8.4. Можно ли заменить WideString на UTF-8?

В пользовательском UI, возможно, выгоднее иметь внутренний UTF-8 text representation, но существующие wide usages не являются взаимозаменяемыми:
- Windows API, принимающие LPCWSTR, требуют адаптер к UTF-16;
- .fnt хранит binary glyph key table, связанный с wchar_t size;
- TextFileStream различает UTF-16 data paths;
- winshim специально реализует Windows CRT ABI.

Даже при выборе UTF-8 как внутреннего представления потребуется явный UTF-16 adapter для этих границ. UTF-8 text API не должен наследовать wchar_t semantics.

## 9. Сквозные цепочки игрового текста

### 9.1. Загрузка локализованного текста → StringTable → интерфейс

Путь каталога:
1. tools/localization/* формирует UTF-8 catalogue и проверяет CP1251/font coverage.
2. TextFormatter выбирает Russian catalogue (src/core/TextFormat.cpp:204–242) и открывает StringTable.
3. StringTable::Open распознаёт .tsv и загружает catalogue (src/core/StringTable.cpp:317–355).
4. ParseTsv делит данные по byte separators; Utf8ToCp1251 переводит translation field в CP1251 bytes (StringTable.cpp:21–97, 99–190, 197–235).
5. StringTable::Lookup возвращает значение в String (StringTable.cpp:480–505).
6. TextFormatter::FormatV расширяет ASCII token syntax, временно откладывает аргументы для placeholders, вызывает Translate/ResolvePlaceholders (TextFormat.cpp:367–388, 439–637).
7. Translate строит hash по байтам исходной строки (TextFormat.cpp:555–568).
8. SetText/HUD caller передаёт narrow char* в DrawHudText / FxText; FFont проходит по bytes и lookup глифа (FFont.cpp:340–440).

В этой цепочке Unicode catalogue становится CP1251 до того, как текст попадает в String. Для замены CP1251 runtime необходимо пересмотреть hash, placeholder translation, glyph coverage и сохранение обратной совместимости ключей.

### 9.2. Загрузка текстового ресурса → TextFileStream → String → игровой компонент

Типичный путь:
1. AssetStream::Open открывает ресурс из диска/архива через AssetIndex.
2. TextFileStream::OpenText вызывает DetectEncoding (TextFile.cpp:91–116).
3. LoadText кладёт narrow payload в String либо wide payload в WideString (TextFile.cpp:119–135).
4. При narrow resource ReadLine возвращает byte substrings; при wide resource ReadLineWide выдаёт UTF-16 code units.
5. Если вызывающий компонент ожидает String, ReadLineNarrow / AssignWide сужает wide input через CRT %S.
6. Потребители — например NameTables.cpp:20–40, IniFile.cpp:25–120, Terrain.cpp:278–300, PediaIndex.cpp и MovieAndGamepad.cpp — разбирают результат по байтам.

У этой цепочки нет общего строгого charset contract для файлов без BOM. Реальная кодировка определяется ресурсным набором и соглашением конкретного файла.

### 9.3. Формирование строки в коде → форматирование → интерфейс

1. Игровой код вызывает g_textFormatter.SetText(...) или String::Format/FormatV.
2. В аргументах могут быть числа, char values, const char*, NameRecord и token lists.
3. TextFormatter раскрывает token grammar, переводит исходное сообщение и вставляет отложенные placeholders.
4. Результат возвращается как char* (TextFormat.cpp:350–388).
5. В UI он проходит в DrawHudText/FxText и попадает в FFont.

Технические token names и placeholder markers — ASCII grammar. User text/argument values должны иметь отдельный encoding contract. Если форматная строка переводится в UTF-8, нельзя продолжать применять к её Length() byte offsets как к character positions без явной byte-level parser boundary.

### 9.4. Шрифт → glyph lookup → измерение → перенос → геометрия

1. FFont::Load читает .fnt: count, count wchar_t glyph keys, texture dimensions, line height, FontGlyph records (FFont.cpp:249–270).
2. ReadGlyphs/glyph map строит mapping из wide character key в FontGlyph (FFont.cpp:623–632).
3. BuildFontText, MeasureText, WrapText, CountGlyphs, VisibleCharacters принимают const char* и считают strlen.
4. GetGlyph(char) преобразует byte в unsigned char key (FFont.h:72–77).
5. Каждый byte обрабатывается как отдельный glyph candidate; неизвестный byte fallback к '?'.
6. Метрики и positions строят quad geometry; ширина зависит от glyph width/overhang/spacing.

Следовательно, новый UTF-8 текст нельзя просто передать в существующий FFont: байты UTF-8 будут интерпретироваться как несколько самостоятельных glyph IDs. Даже валидный UTF-8 input даст неправильное число glyphs/ширину/перенос. Нужен code point decode и определённый mapping к glyphs, либо новый font/shaping path. Старый .fnt формат должен быть совместим через адаптер или версию.

### 9.5. Ввод текста пользователем → хранение → отображение

По найденному UI edit path:
1. FxEditBox::OnKey получает virtual key, вызывает KeyToChar, IsPrintable и InsertChar (FxInputWidgets.cpp:520–570).
2. Windows path использует MapVirtualKeyA; Linux/macOS path — SdlMapVirtualKey. Результат — один char.
3. FxEditBox::AppendChar, InsertChar, Backspace, DeleteChar меняют один char byte (FxInputWidgets.cpp:345–430).
4. m_cursor и GetTextLength() измеряются в strlen bytes (FxInputWidgets.h:130–158).
5. Текст сохраняется в String; визуальный объект FxText получает тот же narrow string.
6. NamePicker для gamepad использует статическую char grid; NewGame.cpp:510–635 принимает alnum byte/space и сокращает имя через Left/Delete.

В просмотренном пути не обнаружен отдельный text-input/IME pipeline, передающий Unicode code points. Это не доказывает отсутствия платформенного input API вне данного UI пути, но существующий FxEditBox/NamePicker path явно byte-oriented и не обеспечивает ввод произвольного Unicode текста.

## 10. Риски совместимости и миграции

### 10.1. Компоненты критического риска

| Компонент | Что ломается при безусловном переходе на UTF-8 | Почему риск критический |
|---|---|---|
| BasicString / String API | Меняются единицы Length/index, semantics Mid/Delete/Find/Capacity; существующие callers принимают byte offsets | Практически все игровые подсистемы зависят от этого контракта |
| AssetIndex / archive names | Изменение encoding/case/hash может изменить имена и CRC, по которым ищутся ресурсы | Ресурсы и архивы перестанут разрешаться; это не только отображаемый текст |
| SaveGame string payloads | Сейчас сохраняется int Length и ровно Length bytes | Новая длина или кодировка меняет бинарный save layout/содержимое и может сделать старые saves несовместимыми |
| FxText binary object | Сохраняет String.Length и Length bytes; загружает как narrow bytes | Бинарные UI objects зависят от прежнего byte representation |
| FNT / FFont | .fnt содержит count и wchar_t glyph IDs; renderer lookup — по каждому char byte | Меняется глифовая модель, metrics, количество quads, layout и ресурсный формат |
| TextFormatter hashes | Hash строится по каждому source byte; каталог содержит ключи, зависящие от исходного текста | Даже если отображение выглядит верно, изменённые байты могут не совпасть с сохранёнными translation keys |

### 10.2. Высокий риск

| Компонент | Причина | Ограничение для миграции |
|---|---|---|
| StringTable/localization | UTF8 → CP1251 pipeline, hashes, placeholders и runtime String values | Сначала решить новый runtime key/text contract и поддержку legacy catalogs |
| TextFileStream | BOM-only detection, no-BOM ambiguous input, UTF16 wide path and narrowing | Ввести explicit encoding policy per resource/source; сохранить старые файлы |
| IniFile / CSV | ASCII delimiters plus byte string operations; encrypted .pse transforms bytes | Отделить syntax/identifiers from values; preserve byte-level legacy reads |
| FFont / TextWrap / Pedia | byte-per-glyph, byte wrapping/truncation, ctype and ASCII markup | Нужен Unicode-aware text layout, не только UTF8 decoding |
| FxEditBox / NamePicker | one-byte input, cursor and delete offsets in bytes | Нужен Unicode platform text input/IME и курсор на grapheme boundaries |
| winshim / CRT | explicit CP1251 mapping, 16-bit wchar and Microsoft formatting dialect | Новый converter должен coexist с compatibility ABI и тестироваться на обеих платформах |
| Windows file APIs | много CreateFileA/FindFirstFileA/GetCurrentDirectoryA; wide paths сужаются | Нужна отдельная path policy и wide Win32 adapter; paths нельзя считать text labels |

### 10.3. Средний/низкий риск и независимые участки

- Строки shader/node/audio cue names, типовые tokens и command identifiers — в основном ASCII/byte identifiers. Их можно оставить в legacy byte domain, пока внешние данные ограничены этим набором.
- CrashHandler уже имеет явно выделенную wide-to-UTF8 conversion для diagnostics; его можно сохранять/развивать отдельно от игрового текста.
- Python localization tools работают с Unicode str и могут развиваться независимо, но output encoding для runtime assets сейчас CP1251 и должен оставаться зафиксированным до решения о новом runtime contract.
- Числовое форматирование и parsing можно рассматривать отдельно от glyph/UI migration, если синтаксис и locale policy определены.

### 10.4. Бинарная совместимость

По коду выявлены следующие форматы, на которые нельзя распространять массовое преобразование без дополнительных решений:

1. **SaveGame NameRecord strings** — SaveGame.cpp:275–320 записывает 4-byte length, затем ровно length bytes, потом gender/plural fields.
2. **FxText binary serialization** — FxText.cpp:142–174 читает/пишет int textLength и ровно textLength bytes.
3. **STBL** — StringTable.h:103 указывает, что m_entrySize — число bytes character payload без length word; ReadEntry учитывает byte/wide payload size.
4. **FNT** — FFont.cpp:693–705 пишет count, chars как count * sizeof(wchar_t), metadata и FontGlyph entries. На текущем target wchar_t — 16 бит.
5. **Ресурсные archive names / CRC** — AssetIndex хеширует lower-case byte sequence. Нельзя менять encoding/case transformation без сохранения существующих ключей.
6. **.pse** — IniFile.cpp:56–88 дешифрует файл побайтно через String::Decrypt/Encrypt; это не Unicode transform.

Старые методы можно оставить как compatibility adapters. Любой новый serialized Unicode representation требует versioning либо новой sidecar/overlay схемы; нельзя просто записывать UTF-8 bytes под старой трактовкой длины и ожидать, что все старые ресурсы останутся совместимы.

## 11. Рекомендуемая последовательность будущей миграции

Порядок ниже — архитектурная рекомендация, не план уже начатой реализации.

### Этап 0. Зафиксировать контракты до изменения кода

- Разделить значения по смыслу: opaque identifiers/paths, legacy encoded byte text, UTF-8 text, UTF-16 OS buffers, binary payloads.
- Для каждого внешнего формата записать текущую кодировку, units length, BOM rules, invalid-input behavior, case/hash rules.
- Добавить/сохранить regression fixtures для старых save data, STBL, FNT, archive indexes and text resources.

### Этап 1. Определить API и имена единиц измерения

- Не менять String задним числом в сторону неявного UTF-8.
- Оставить legacy String contract явно byte-oriented.
- Ввести отдельное представление для UTF-8 text, где byte length и character iteration не смешаны.
- Разнести API, например byte size/byte offset, code-point iteration и grapheme iteration — точные имена должны быть частью архитектурного решения.
- Сохранить отдельные UTF-16 adapters для Win32 и бинарных legacy formats.
- Не подменять std::string на UTF-8 type автоматически: std::string тоже не хранит encoding metadata.

### Этап 2. Формализовать boundary codecs

- Определить строгий UTF-8 decoder/encoder и политику invalid sequences.
- Определить источники CP1251/CP1252 и не выводить charset по locale процесса.
- Добавить полноценную обработку UTF-16LE/BE или явно запретить неподдерживаемые варианты; не называть текущую UTF-32 BOM ветку поддержкой UTF-32.
- Для filesystem paths определить отдельные правила: Windows wide API; Linux byte paths/UTF-8 conventions; сохранение архивной идентичности.
- Убрать зависимость нового text path от ambient setlocale.

### Этап 3. Сохранить legacy data domains

- Оставить AssetIndex resource names, archive key hashing и неизменённые бинарные save/resource formats в legacy-byte adapters.
- Не менять алгоритм ключевого hash до отдельного решения о compatibility mapping.
- Для старого STBL и .fnt реализовать read adapters, а не reinterpret_cast нового UTF-8 data.
- Для SaveGame — определить migration/versioning policy, чтобы старые сохранения продолжали читаться.

### Этап 4. Разделить syntax и значения в локализации/форматировании

- Токены __NUM, __STR, __CHAR, variable names и placeholder markers оставить явно ASCII grammar.
- Отделить source lookup key/hash от translated display text.
- Определить, в какой encoding попадают format arguments; избежать неявных %S/locale conversions.
- Сохранять текущий hash для legacy catalog path либо мигрировать catalogue keys контролируемо.
- Сначала перевести StringTable/TextFormatter на новые boundary types, затем их UI callers.

### Этап 5. Шрифты и отображение

- Выбрать Unicode-aware font model: code point mapping, fallback behavior, metrics and possibly shaping.
- Решить поддержку combining marks, variation selectors, bidirectional scripts и non-BMP characters.
- Сохранить старые .fnt glyph IDs через adapter либо добавить версионированный формат.
- Измерение, количество glyphs и geometry должны работать по декодированному тексту, а не по UTF-8 bytes.
- ASCII markup (<COLOR:...>, pad-button tokens) парсить отдельным syntax layer.

### Этап 6. Переносы, компоновка и Pedia

- Переносить по Unicode break opportunities, а не фиксированным byte count.
- Для обрезания и курсора использовать grapheme cluster boundaries, если это интерфейсная операция над пользовательским текстом.
- Разделить topic IDs, link keys, file names and display titles.
- Проверить ellipsis, markup, inline icons и mixed direction text.

### Этап 7. Ввод текста

- Добавить platform text-input path, который может получать Unicode text/IME commit, а не только virtual-key-to-char.
- Хранить cursor/selection в определённых text positions; UI cursor movement and delete должны быть согласованы с grapheme boundaries.
- Сохранить отдельный byte/ASCII путь для hotkeys, commands и keymap.
- Пересмотреть player/ship names and name picker independently; fixed ASCII name grid не является Unicode keyboard.

### Этап 8. Save/resource formats and rollout

- Сохранить чтение старых saves and binary assets через compatibility loaders.
- Новый формат делать версионированным с явными units и encoding markers.
- Для локализации можно сначала оставить UTF-8 catalogue tooling, затем сменить runtime overlay output только вместе с TextFileStream/StringTable/FFont consumers.
- Переводить компоненты по dependency order и проводить round-trip tests на ресурсах, а не только unit tests над string primitives.

### Что можно мигрировать независимо

- Python tooling и документацию — при сохранении current CP1251 output contract.
- Crash diagnostics UTF-8 output path.
- ASCII-only identifiers, token syntax, key names and command grammar — оставить в opaque byte domain.
- Numeric parsing/formatting можно улучшать отдельно после фиксации locale policy.
- Новые лог-сообщения/вспомогательные инструменты могут сразу использовать UTF-8, если их граница отделена от legacy game String.

### Что требует предварительного изменения базового API или adapter

- UI display strings, FFont, TextWrap, Pedia, FxText, FxEditBox.
- TextFormatter translation result/arguments, если runtime values должны перейти на UTF-8.
- TextFileStream и все его потребители, если нужно единообразное decoding behavior.
- SaveGame and resource binary writers/readers — только после сохранения compatibility and versioning design.
- AssetIndex/paths — требуют отдельного path/identifier contract, не являются частью массовой text conversion.

## 12. Вопросы, которые нужно решить в архитектурном документе

1. Какое представление является основным для нового пользовательского текста: UTF-8 bytes с явным API, UTF-16 code units или иной тип? Что остаётся legacy adapter?
2. Что именно означает Length у каждого типа: bytes, code units, code points или grapheme clusters? Должны ли API имена отражать единицу?
3. Какие операции нужны на byte level, а какие — на Unicode text level? Как обеспечить отсутствие implicit conversion?
4. Как обрабатываются invalid UTF-8, unmappable CP1251, unpaired UTF-16 surrogates, NUL и non-BMP characters?
5. Какой Unicode normalization/case policy используется для отображаемого текста, идентификаторов и путей? Эти три domain нельзя смешивать.
6. Как сохранить existing StringTable hashes и translation keys при переходе runtime text на Unicode?
7. Сохраняется ли CP1251 как compatibility format для старых loose resources и STBL? На какой срок?
8. Как версионировать SaveGame, FxText, FNT и любые другие бинарные форматы? Нужно ли поддерживать write-old/read-old режимы?
9. Что является font glyph key: Unicode scalar, glyph ID, 16-bit legacy key или shaped glyph index? Как отображаются старые .fnt resources?
10. Нужны ли grapheme-aware cursor movement, selection, deletion and truncation? Для пользовательского UI ответ практически должен быть да.
11. Как обрабатываются bidirectional scripts, combining marks, variation selectors, emoji и shaping?
12. Какой input API обеспечивает IME/text composition на Windows/Linux, отдельно от hotkeys?
13. Как кодируются filesystem paths на Windows и Linux? Как сохранить старые asset CRC/name keys?
14. Каким образом numeric formatting и case conversion изолируются от process-global CRT locale?
15. Где остаётся wchar_t/UTF-16 ABI boundary и кто владеет его conversion/lifetime?
16. Какова граница ответственности между игрой и vendored Gamebryo/Miles APIs, где текстовые интерфейсы всё ещё char*?
17. Какие user-visible поля сегодня одновременно используются как identifiers/paths/save keys и должны быть разделены на разные значения?
18. Какие acceptance tests проверяют round-trip: source resource → decode → UI → save → reload, а не только корректное преобразование одной строки?

## Методика и границы аудита

### Проверенная область

- Все 379 C/C++-файлов в src/ проверены поиском по типам и внутреннему API (String, WideString, BasicString, m_chars, Length, Capacity, GetBuffer, ReleaseBuffer, SetLength, AssignWide, AssignNarrow, wchar_t, std::string/std::wstring, narrow/wide CRT, ctype, memory copy routines). Значимые совпадения проверялись в контексте вызова; случайные совпадения, где Length относился к математическим векторам/контейнерам или memcpy копировал геометрию, не классифицировались как string use.
- Подробно прочитаны ключевые реализации src/core/String.h/.cpp, TextFile.h/.cpp, StringTable.h/.cpp, TextFormat.h/.cpp, IniFile.cpp, FileStream.cpp, AssetIndex.cpp, FFont.h/.cpp, FxText.cpp, FxInputWidgets.cpp, TextWrap.cpp и representative consumers из game/menu/pedia/platform/render/terrain/audio.
- Проверены linux/winshim и linux/compat, Linux build flags, String/TextFile test harnesses, localization validators/builders/runtime encoding tests.
- Просмотрены интеграционные API границы Gamebryo для NiStringExtraData, NiTextKey и NiAVObject names.

### Vendor / third-party boundary

В дереве на указанном SHA присутствуют 1,123 C/C++-файла в группах third_party/gamebryo-1.2.2, milessrc/src, linux/d3dx и linux/miles. Они не были построчно классифицированы как собственный код игры. Для этого аудита проверены точки вызова и выбранные публичные интерфейсы, включая:
- NiStringExtraData.h: принимает/возвращает const char*;
- NiTextKey.h: text хранится как char*;
- NiAVObject.h: GetObjectByName принимает const char*.

Это подтверждает, что char* boundary у vendor API существует, но не даёт основания утверждать, что весь внутренний текстовый контракт всех vendor компонентов уже полностью классифицирован. Перед заменой этих ABI/API нужна отдельная vendor-focused работа. Не следует считать, что их сериализация, binary layout или внутренний parsing автоматически совместимы с Unicode.

### Неустановленные / требующие дальнейшего исследования детали

- В src/ std::string обнаружен, в частности, как контейнер значений каталога в StringTable и как элемент audio log в SharedSoundData.cpp; std::wstring в проверенном first-party src/ не обнаружен. Полный набор вызовов std::string за пределами этих consumers не следует считать эквивалентом UTF-8; сам тип не задаёт кодировку.
- Не все ресурсы и сохранения анализировались по бинарным дампам; выводы о форматах основаны на конкретных readers/writers в исходниках.
- Поведение Windows CRT conversion зависит от toolchain/runtime code page и требует отдельного теста на поддерживаемой Windows конфигурации.
- Для всех конкретных runtime files без BOM charset нельзя надёжно вывести только из TextFileStream; encoding convention следует фиксировать в manifest/архитектурных правилах.
- По просмотренному FxEditBox пути не найден Unicode IME text input, но отдельные platform input paths вне данного edit widget следует подтвердить при реализации.
- Вызовы Gamebryo/Miles, которые принимают const char*, требуют отдельного выяснения: какие аргументы являются human text, какие — names/IDs/paths, и есть ли сериализация на стороне vendor.

## Итог

В текущем репозитории String — прежде всего byte string API без метаданных кодировки; для runtime Russian text его основной legacy contract — CP1251. WideString — 16-bit wchar_t container, используемый для UTF-16/Windows compatibility, а не универсальная Unicode text abstraction. При этом часть строковых значений вообще не является пользовательским текстом: это пути, ключи, имена ресурсов, токены, hashes и бинарные payloads.

Наиболее опасные для массовой замены зависимости — байтовые индексы и глифовая модель FFont, ресурсные hashes/paths, StringTable translation hashes и форматы сохранений/бинарных UI/font ресурсов. Безопасный переход требует явного разделения text/identifier/path/binary domains, отдельных encoding adapters, Unicode-aware layout/input и versioned compatibility strategy.