# Formatter Package 3F — финальный аудит исключительных диалоговых цепочек

**Статус аудита:** read-only аудит был принят владельцем проекта; его исходный baseline и результаты анализа сохранены как исторические. Реализация всех 33 операций Package 3F позднее выполнена в PR #156; текущий статус приведён в заключительном разделе.  
**Baseline:** e5c2cc66c9fa67a8c6df719efb137b207a1d45a5.  
**Платформа:** Linux / Arch Linux.  
**Объём:** TownMenu::VisitMerchant, TownMenu::DivideLoot, prize-ship panel в TradeScreen::Draw.  
**Операции:** 33 прямых formatter-вызова — 16 SetText и 17 AppendText.

## 1. Объём и ограничения

| Участок | SetText | AppendText | Всего |
|---|---:|---:|---:|
| TownMenu::VisitMerchant | 3 | 0 | 3 |
| TownMenu::DivideLoot | 6 | 14 | 20 |
| TradeScreen prize-ship panel | 7 | 3 | 10 |
| **Итого** | **16** | **17** | **33** |

Отдельное сообщение TradeScreen::Draw «Your fleet is full» (1 операция) и Shipwright refusal (1 операция) в Package 3F не входят и остаются отдельными пунктами. Проверялись исходники baseline, formatter contract, игровые состояния и вызывающие/вызываемые пути, а также русские статические и динамические таблицы. Это статический аудит: runtime formatter, игра, visual parity и тесты не запускались.

## 2. Общий контракт будущей миграции

Каждый исходный SetText/AppendText — самостоятельная форматирующая операция. AppendText не превращает несколько исходных вызовов в один lookup: legacy-последовательность форматирует фрагмент, расширяет токены, выполняет lookup/перевод и разрешение placeholders для этого фрагмента, после чего добавляет результат к накопленному буферу. Будущая UTF-8 реализация должна сохранять lookup на уровне каждого исходного фрагмента, включая literal-only фрагменты.

Для логической цепочки UTF-8 staging должен публиковать только полностью сформированный результат. При отказе не должен попадать в UI частичный UTF-8 префикс. Legacy fallback должен воспроизводить всю соответствующую форматирующую цепочку, а не только последний неудачный AppendText.

Fallback не должен повторно запускать игровые действия, RNG, смену состояния, переходы сцен, изменение состава флота, morale, возраст, расход/перемещение грузов или иные side effects. Случайные значения, выбранные ветви и индексы должны быть сохранены и использованы в обеих текстовых ветках. Не требуется менять глобальные String/WideString, формат сохранений, P64X, FPK IDs, CRC или несвязанные подсистемы.

## 3. TownMenu::VisitMerchant — три операции и шесть отказов

В Modern-ветке выбирается один из шести статических ASCII-текстов:

| Условие | Текст | Hash |
|---|---|---:|
| Индейский город, отношения включены, артефакт отсутствует | g_textIndianNoHelp | 4A8EF73F |
| Индейский город, отношения включены, артефакт есть | g_textIndianCruel | CC603748 |
| Pirate Haven, отношение ниже hostile threshold | g_textPirateHunter | EC07CDB5 |
| Pirate Haven, иное состояние отношений | g_textCaptainGrudge | 14F2B6ED |
| Вражеский европейский город при состоянии войны | g_textMerchantEnemy | 9B5BBFE5 |
| Остальной применимый европейский отказ | g_textMerchantVillain | A0C747A1 |

Если конкретный отказ не выбран, используется общий fallback с NATIONALITY. Его аргумент — allegiance игрока, (int)g_player.allegiance, а не национальность текущего города. Испанская ветка heretics сохраняет отдельное условие исключения.

g_textIndianNoRisk не относится к VisitMerchant: он используется в TownLeaders::SpeakToIndianChief. Его нельзя добавлять в шесть вариантов VisitMerchant.

Для конкретного refusal вызывается SetText(refusal), затем WordWrap(48, 0); окно использует g_hudWidth / 16 и g_hudHeight / 16. Общий NATIONALITY fallback имеет другую геометрию: g_hudWidth / 4 и g_hudHeight / 12. Порядок сцены: BeginLeaderScene, настройка анимации, показ одного сообщения, TownMenuFadeOutScene, EndLeaderScene. Не менять callback UpdateLeaderScene, timeout, порядок cleanup и геометрию.

Если UTF-8 форматирование конкретного отказа не удалось, legacy replay должен повторить именно выбранный refusal. Переход к общему NATIONALITY сообщению допустим только в исходной ветке, где refusal == NULL; ошибка UTF-8 не должна менять смысл отказа.

Шесть английских строк — статические литералы. Их hash значения вручную воспроизведены по алгоритму исходника; точных соответствующих строк в проверенных localization/ru/strings.tsv и strings-dynamic.tsv не найдено. Это не runtime lookup test и не утверждение о поведении всех возможных ресурсов или иных локалей.

## 4. TownMenu::DivideLoot — 20 операций и игровые переходы

### 4.1 Расчёт долей

Процент игрока задаётся массивом [5, 10, 20, 30, 50] по g_difficulty:
- playerShare = sharePercent[g_difficulty] * gold / 100;
- crewShare = (gold - playerShare) / crew, если crew != 0;
- при crew == 0 crewShare равен 0.

В обычном режиме shareStep = gold / (crew + 1) / 25. Для reformed crew happiness вызывается GetReformedShareStep(), который возвращает GetDivisionPayPerMonth(). Та ветка рассчитывает месячную долю с учётом weariness, crew и difficulty: weariness и crew имеют нижнюю границу 1, asked = (difficulty + 4) * months * crew, результат округляется как (gold + asked / 2) / asked.

shareStep выбирает один из пяти текстов: paltry, modest, willing, gladly или small fortune. Каждый содержит @NUM и управляющий байт \x01, который необходимо сохранить. TTK_NUMBER=1 обрабатывается inline как «1»; другие числа проходят через placeholder вида @__NUMn.

### 4.2 Логические сообщения

Вызовы образуют несколько сообщений:
1. Начальное предложение: SetText вступления, AppendText выбранного shareText, имени флагмана, личной доли игрока и вариантов согласия/отказа.
2. После согласия — новое сообщение о здоровье/возрасте через один из двух SetText вариантов; затем AppendText о refit флагмана и новом плавании.
3. Ветка сложности и золота добавляет три варианта (continue/advance/retire либо continue/revert/retire) или два (continue/retire). Ветка двух вариантов выставляет twoChoices.
4. Для возрастной границы выхода из карьеры сообщение заменяется новым SetText о завершении карьеры и дополняется числом лет.
5. Обычное подтверждение retirement — отдельный SetText.
6. Каждый месячный текст — самостоятельный SetText вида @MONTH @NUM.

Каждый AppendText выполняет собственную форматирующую обработку и fragment-level lookup. Нельзя переносить перевод на всю собранную цепочку.

### 4.3 Выборы и возраст

Career choices зависят от сложности и количества золота:
- difficulty ниже Swashbuckler и золото не ниже порога повышения: Continue / Advance / Retire;
- difficulty выше Apprentice и золото ниже порога: Continue / Revert / Retire;
- остальные состояния: Continue / Retire.

Индекс retire вычисляется через !twoChoices + 1. При обычном выборе retire показывается отдельное подтверждение с исходными индексами и результатом выбора.

GetAgeLevel() вызывается после согласия делить добычу. Функция вычисляет уровень возраста, обновляет g_player.aging и ограничивает его диапазоном 0..2; уровень возраста ограничивается диапазоном 0..7. Это игровая операция, а не безопасная для повторного вызова часть форматирования.

На возрастной границе выхода из карьеры исходный код принудительно заменяет результат окна выражением choice = !twoChoices + 1. Это происходит и если окно вернуло MBR_CANCELLED: дальнейшая ветка ведёт к retire, а обычное подтверждение не показывается. Миграция не должна превращать это в обычную отмену.

### 4.4 Morale и RNG

SetDivisionMorale() зависит от FIX_DivideLootMorale:
- без fix morale устанавливается во время показа предложения; повторное открытие/отказ от деления может повторно менять morale;
- с fix morale выставляется после согласия один раз, с защитой moraleDivided.

Текстовая миграция обязана сохранить обе ветки и не вызывать SetDivisionMorale повторно из-за форматирующего fallback.

Условие исходного месячного цикла повторно вычисляет rand() % 6 + 6 при каждой проверке, включая последнюю проверку выхода. Число сообщений лежит в диапазоне 6..11, но RNG-вызов не является заранее вычисленной константой. При UTF-8 staging нельзя повторно выполнять условие цикла или получать новые random values для legacy fallback. Следует сохранить фактически выбранное число месяцев/последовательность значений. Иначе меняется RNG parity и потенциально дальнейшее игровое состояние.

Сериализация не требует изменений. Форматирование не должно повторно вызывать GetAgeLevel(), SetDivisionMorale(), RNG, начисление/перерасчёт денег, обновление флагов, выход из карьеры или переход к новому плаванию.

### 4.5 Реализация Task 3 — UTF-8 migration

**Статус:** реализация добавлена; окончательная приёмка зависит от Linux/Arch CI и результатов CTest.

Все 20 исходных formatter call sites SetText / AppendText в DivideLoot переведены на отдельные typed UTF-8 formatting helpers для Modern/Russian-пути:
- первоначальное предложение с пятью вариантами доли;
- SHIPNAME, DIFFICULTY, SHARE и числовые аргументы;
- оба health-текста, refit-фрагмент и все три ветви карьерных вариантов;
- retirement override с последующим NUM;
- обычное подтверждение retirement;
- самостоятельное MONTH + NUM сообщение внутри месячного цикла.

Каждый исходный фрагмент проходит отдельный TextFormatter::FormatUtf8; fragment-level lookup не объединён в lookup всей строки. Для SHIPNAME используется Utf8FormatName::TryCreate, для list-токенов — Utf8FormatArgument::ListIndex, для чисел — Number. Literal-only API не используется.

UTF-8 результат собирается во временной строке и публикуется целиком через bounded buffer adapter. Путь включён только для Russian и выключен в Pirate Day; non-Russian, Pirate Day и non-Modern используют legacy formatter. Перед публикацией проверяется, что m_output указывает на g_strBuffer и m_outputSize точно равен sizeof(g_strBuffer).

Особое разделение сохранено в начальном предложении: исходный SetText и первый AppendText форматируются до SetDivisionMorale, остальные фрагменты — после него. При UTF-8 failure полный legacy replay выполняет только formatter operations и не повторяет morale/gameplay side effect. В legacy locale первые операции остаются на исходных местах относительно morale. В карьерном сообщении при retirement сначала обрабатываются исходные health/refit/choice fragments, затем retirement SetText заменяет видимый текст и добавляется NUM, как в исходной цепочке.

Формулы playerShare / crewShare, вычисление shareStep, выборы twoChoices, GetAgeLevel, SetDivisionMorale, принудительный retirement, RNG loop и его повторное вычисление условия не менялись. rand() остаётся в исходном for condition; helper-ы не вызывают RNG, GetAgeLevel или morale-функции.

**Тестовая граница:** production-linked tests вызывают узкие production formatter helpers через PIRATES_TOWNMENU_VISIT_TESTING wrappers. Эта конфигурация исключает полную интерактивную DivideLoot(); тесты не заявляют выполнение всей игровой функции, сцены или визуальную parity. Существующий CTest scenario game.formatter_package_3b.visit_town.at_sea_side_effects расширен formatter-chain checks, а уже зарегистрированный Package 3F source-contract test проверяет call-site count, типы аргументов, порядок morale/formatting, возрастной выбор и RNG condition. linux/tests/CMakeLists.txt и число CTest registrations не менялись.

## 5. TradeScreen prize-ship panel — 10 операций

### 5.1 Захват и fleet invariant

После победы BattleCannon пытается захватить корабль, если g_player.nShips меньше capture limit. Затем получает fleetSize и передаёт fleetSize - 1 в ShowCapturedLootScreen вместе с признаком kept.

CaptureShip() просматривает первые FLEET_SIZE слотов (FLEET_SIZE = 8), находит первый ST_None, копирует туда призовой корабль и увеличивает nShips. Для штатного состояния флота подтверждён не только подсчёт занятых слотов, но и префиксный инвариант:

~~~text
g_ships[0 .. nShips-1] заняты;
g_ships[nShips .. FLEET_SIZE-1] свободны.
~~~

Доказательства по штатным операциям:
- InitializeGameData обнуляет исходные данные кораблей; ResetPlayer(true, RST_LoseEverything) устанавливает стартовый корабль в slot 0, nShips = 1 и очищает слоты 1..7.
- CaptureShip() записывает корабль в первый свободный слот и увеличивает nShips. При исходном префиксе первый свободный слот ровно nShips.
- RemoveShipFromFleet() сдвигает следующие активные слоты влево, уменьшает nShips и освобождает последний слот. Проверены пути удаления через RemoveShipAndCargoFromFleet / потопление, Shipwright / продажу, FleetStatusScreen / отказ от корабля, Missions / потерю флагмана и TradeScreen::Close() / удаление призового корабля.
- MakeFlagship() отдельно проверен: временно освобождает slot 0, переносит выбранный корабль в начало через CaptureShip(), удаляет исходную копию, затем возвращает старый флагман в последний активный слот. UI позволяет выбрать только shipIndex > 0. Промежуточное состояние не является завершённым состоянием флота.
- NPC/world ships не занимают первые восемь fleet slots: FindFreeShip() начинает поиск с FLEET_SIZE. MoveShip различает player fleet и world ship по индексу; удаление NPC не сдвигает player fleet.

Следовательно, после успешного CaptureShip() призовой корабль находится в slot fleetSize - 1. При штатном игровом состоянии проверка nShips < 6 гарантирует наличие свободного слота, поэтому отказ CaptureShip() при этом условии исключён. Цикл TradeScreen::Draw по индексам [0, prize) учитывает все предыдущие корабли без пропусков; призовой корабль учитывается отдельно.

**Оговорка о загрузке:** LoadOrSaveGameCore() восстанавливает g_player и g_ships из сохранения, но не валидирует и не нормализует непрерывность слотов. Доказательство относится к штатному игровому процессу и корректным сохранениям, созданным штатными путями. Искусственно повреждённое сохранение может нарушить предпосылку; загрузчик её не исправляет.

### 5.2 Панель, crew calculation и side effects

Панель находится в production/non-Headless ветке Draw и показывается только при наличии призового индекса и m_prizeOffered.

Основной текст формируется тремя операциями: SetText вступления; AppendText с шаблоном «(@SHIPTYPE, @NUM tons)»; затем один из двух AppendText вариантов о crew shortfall или crew requirement. fleetCrew — сумма CalculateCrewRequirement(i) для всех i < prize. available = g_player.crew - fleetCrew. Сравнение available с requirement призового корабля выбирает один из двух текстов.

Остальные независимые SetText панели: Keep her, Sink her, предупреждение о снижении скорости, Hull Damage: @NUM%, Sail Damage: @NUM% и No Upgrades. Всего 10 операций: 7 SetText и 3 AppendText. IsFleetSpeedReduced() использует локальные расчёты crew/spare и сам по себе не меняет g_player.

TradeScreen получает состояние prizeOffered и индекс приза из ShowCapturedLootScreen; начальное m_keepPrize — true. При выборе Sink SetKeepPrize(false) выполняет DumpCargoToFit; это может изменить cargo. Последующее переключение обратно на Keep не отменяет уже выполненные продажи/изменения груза. При Close() незасохранённый призовой корабль удаляется из флота по соответствующему последнему slot. Эти side effects не должны выполняться повторно при форматирующем fallback. В Headless-ветке SetKeepPrize меняет только флаг m_keepPrize.

### 5.3 Русские dynamic keys и ручные hash-проверки

Для Linux baseline с legacy codepage 1251 вручную воспроизведён алгоритм исходника hash = hash * 33 + byte. Это расчёт hash-значений, не запуск formatter и не runtime lookup.

| Строка после форматирования / placeholder expansion | Hash |
|---|---:|
| (Шлюп, @__NUM0 tons) | 7913A4CF |
| (Шлюп, 1 tons) | 24666722 |
| Шлюп (@__NUM0 tons) | C59D0DA3 |
| Hull Damage: @__NUM0% | 39DE88B1 |
| Hull Damage: 1% | BF20ABA4 |
| Sail Damage: @__NUM0% | AFCE79E5 |
| Sail Damage: 1% | 3410C5D8 |

В проверенном strings-dynamic.tsv (11 871 строка) есть 096888DB — шаблон @SHIPTYPE (@NUM tons), C59D0DA3 — альтернативный шаблон «Шлюп (@__NUM0 tons)», CE96C0F6 — «Шлюп (1 tons)». Не найдены точные production-key варианты с запятой и внешними скобками «(Шлюп, @__NUM0 tons)» / «(Шлюп, 1 tons)», а также перечисленные Hull Damage и Sail Damage keys. Соседние записи не эквивалентны production-строке: отличаются пунктуация/структура шаблона.

Hash правильной строки «Sail Damage: 1%» — 3410C5D8. Точные ASCII bytes:

~~~text
53 61 69 6C 20 44 61 6D 61 67 65 3A 20 31 25
~~~

Ошибочная промежуточная запись с фрагментом «Daile» удалена. Остаётся только корректная последовательность. Hash рассчитан вручную; runtime-проверкой formatter он не является.

## 6. Тестовые границы и предлагаемые сценарии

Существующий test configuration с PIRATES_TOWNMENU_VISIT_TESTING заменяет/исключает реальные VisitMerchant и DivideLoot через stub translation unit. Поэтому зелёные тесты этой конфигурации сами по себе не доказывают production-поведение этих функций. Нужен production-linked harness либо стабильная тестовая граница с реальными функциями и TextFormat implementation.

Предлагаемые сценарии:
1. VisitMerchant: все шесть конкретных отказов; общий fallback; allegiance игрока, отличное от нации города; разная геометрия окон; полный порядок leader-scene cleanup.
2. VisitMerchant fallback: ошибка UTF-8 в выбранном refusal; replay того же refusal без переключения на NATIONALITY.
3. DivideLoot arithmetic: пять difficulty shares, crew=0, граничные crew/gold, все пять shareText вариантов, сохранение \x01 и TTK_NUMBER=1.
4. DivideLoot branch matrix: три career ветки, правильные индексы, две/три кнопки и отдельное подтверждение обычного retire.
5. DivideLoot age: возрастные тексты, уровень 7, принудительный retire и MBR_CANCELLED.
6. DivideLoot morale: FIX_DivideLootMorale включён/выключен, повторное предложение и точное число side effects.
7. DivideLoot RNG: фиксированный seed и журнал rand(), включая финальную проверку условия месячного цикла; одинаковая последовательность после форматирующего отказа.
8. Prize ship: packed fleet sizes, захват, prize index = fleetSize - 1, fleetCrew/available и оба crew текста.
9. Fleet invariant: инициализация, CaptureShip, удаление каждого активного индекса, MakeFlagship, потопление/продажа/отказ, удаление prize и разграничение NPC slots.
10. Prize controls: Keep/Sink, DumpCargoToFit, переключение обратно на Keep, Close() и удаление последнего корабля.
11. RU dynamic lookup: реальные strings-dynamic.tsv, точный production format с запятой/скобками, оба NUM значения, Hull/Sail Damage и TTK_NUMBER=1.
12. Build/UI boundaries: production non-Headless panel и Headless compile path; wrapping, layout и visual parity.

Это план тестов, а не отчёт об их запуске. Ни один сценарий не выполнялся в рамках данного аудита.

## 7. Источники и диапазоны

Все диапазоны относятся к baseline e5c2cc66c9fa67a8c6df719efb137b207a1d45a5.

| Файл | Диапазон / символ | Назначение |
|---|---|---|
| src/town/TownMenu.cpp | VisitMerchant, около 270–305 | Отказ, шесть вариантов, токен и UI |
| src/town/TownMenu.cpp | DivideLoot, около 350–530 | Доли, formatter chain, choices, morale, age, RNG |
| src/core/TextFormat.cpp | FormatV, ExpandTokens, Translate, ResolvePlaceholders | Фрагментная обработка и lookup |
| src/game/Challenge.cpp | GetDivisionPayPerMonth, GetReformedShareStep | Формула reformed share |
| src/game/GameState.cpp | InitializeGameData, CaptureShip, RemoveShipFromFleet, MakeFlagship, GetAgeLevel | Fleet invariant и возраст |
| src/game/SaveGame.cpp | ResetPlayer, LoadOrSaveGameCore | Инициализация / сериализация |
| src/game/ShipSpawn.cpp | FindFreeShip, EndShipGroupMission | Разделение fleet и NPC slots |
| src/battle/BattleCannon.cpp | prize capture / ShowCapturedLootScreen | Условие захвата и prize index |
| src/town/TradeScreen.cpp | constructor, SetKeepPrize, Close, TradeScreen::Draw | Prize state, controls, display and removal |
| src/sailing/FleetAndLandmarks.cpp | RemoveShipAndCargoFromFleet | Удаление корабля и cargo |
| src/sailing/MoveShip.cpp | потопление корабля | Разделение player fleet / world ship |
| src/ui/FleetStatusScreen.cpp | кнопки флота и выбор flagship | Доступные пути смены флагмана |
| src/town/Shipwright.cpp | продажа корабля | Удаление корабля из флота |
| src/quest/Missions.cpp | потеря флагмана | Удаление slot 0 при допустимом размере флота |
| localization/ru/strings.tsv | проверенные static keys | Отсутствие прямых RU строк для шести отказов |
| localization/ru/strings-dynamic.tsv | 11 871 строка | Сопоставление dynamic keys и ручных hash |
| docs/formatter-package-3-inventory.md | Package 3 inventory | Исходные границы и количество операций |

## 8. Финальное заключение

Package 3F — принятый read-only аудит 33 formatter operations: VisitMerchant (3), DivideLoot (20), TradeScreen prize-ship panel (10). Зафиксированы refusal dispatch и геометрия окон, fragment-level formatter semantics, игровые и RNG side effects, переходы карьеры/возраста, prize ship control flow, crew calculation и подтверждённый для штатной игры префиксный инвариант fleet slots.

Два замечания к предыдущей редакции закрыты: непрерывность слотов доказана через инициализацию, добавление, все найденные пути удаления, MakeFlagship и разделение NPC slots; ошибочные bytes «Daile» удалены, для «Sail Damage: 1%» оставлены только правильные bytes и hash 3410C5D8.

**Исторический аналитический вывод (на baseline e5c2cc66):** Package 3F был принят как read-only аудит; на тот момент код и тесты не менялись, runtime formatter checks и visual parity не выполнялись, а реализация не была авторизована. Последующие implementation follow-ups ниже отражают более позднее состояние и supersede эту формулировку для мигрированных частей пакета.

 
## Generic VisitMerchant NATIONALITY fallback

Обе исходные ветки общего отказа «We do not trade with @NATIONALITY heretics.» используют отдельный typed UTF-8 helper. Аргумент allegiance передаётся как ListIndex; UTF-8 разрешён только для русского языка вне Pirate Day. При ошибке helper вызывает исходный SetText(source, allegiance), сохраняя legacy substitution. Шесть selected literal refusals остаются в отдельном helper. Тесты проверяют lookup каталога по hash развёрнутого предложения, substitution, formatter/copy fallback, non-Russian и Pirate Day.


## TradeScreen prize-ship panel — реализация UTF-8

### 5.4 Реализация UTF-8 и production-linked проверки

Панель переведена на additive UTF-8 formatter без изменения английских source strings. Основная цепочка вступления, типа/вместимости и одной из двух crew-веток форматируется во временный буфер; она публикуется только после успешного форматирования всех трёх фрагментов. Ошибка любого фрагмента вызывает один полный replay исходной legacy-цепочки SetText/AppendText. SHIPTYPE передаётся как типизированный ListIndex, числовые параметры — как Number.

Шесть независимых подписей панели форматируются отдельно: Keep her, Sink her, условное fleet-speed warning, Hull Damage, Sail Damage и No Upgrades. Pirate Day сохраняет legacy formatter hooks; не-русский язык также остаётся на legacy пути. Условия показа панели, prize index, расчёты crew, WordWrap(48, 0), HUD geometry, model/upgrade rendering и игровые state transitions не меняются.

Production-linked target вызывает настоящий TradeScreen::Draw() с отдельным compile-time testing switch для выполнения prize-panel блока. Остальная часть экрана остаётся Headless; HUD text/measure/panel вызовы предоставляются test stubs, а вызов отрисовки 3D prize model остаётся renderer boundary. Сценарии покрывают fleetSize 2/4/6 и prize index = fleetSize - 1, обе crew-ветки, оба состояния fleet-speed warning (Keep/Sink), damage, no-upgrades/upgrades, полный legacy fallback при ошибке второго фрагмента, Pirate Day и отсутствие панели без prize. В fallback-тесте сравнивается fleet/cargo snapshot до и после Draw, чтобы форматирование не меняло игровое состояние.


## DivideLoot production control-flow verification

The production-linked `townmenu_visit_utf8_check` target now has a narrow `PIRATES_DIVIDE_LOOT_TESTING` switch that compiles the real `DivideLoot()` body while keeping unrelated VisitTown handlers headless. Two scenarios execute the age-7 forced-retirement path with a scripted `MBR_CANCELLED` result and verify exactly one age query, both scene lifecycles, the single player-share bank operation, retirement/quit state, both `FIX_DivideLootMorale` settings and the absence of new-voyage side effects. A third scenario executes the full new-voyage path and verifies PassTime, every OnNewMonth/ship-bell/message-box call, player reset/allocation, and the next RNG value after the loop so the original final condition draw is included. Formatter-helper cases remain supplemental coverage for all text fragments.


## Текущий implementation status — PR #156 (merged)

PR #156 объединён в upstream `main` коммитом `ef193d43b0308e8baaab542df0ec6d007a8ceba5`. Все 33 операции Package 3F мигрированы:

| Участок | Всего | Migrated | Remaining |
|---|---:|---:|---:|
| VisitMerchant | 3 | 3 | 0 |
| DivideLoot | 20 | 20 | 0 |
| TradeScreen prize panel | 10 | 10 | 0 |
| **Total** | **33** | **33** | **0** |

### Production-linked coverage and limits

- **VisitMerchant:** migrated все три операции, включая шесть выбранных refusal strings и общий typed `NATIONALITY` fallback. Production formatter helpers и fallback paths исполняются в тестах; source-contract проверяет реальные call sites. Полный вход через VisitMerchant/leader scene в harness не исполняется.
- **DivideLoot:** все 20 formatter operations переведены на typed UTF-8 chain. Test switch включает настоящий `DivideLoot()` body в TownMenu harness. Три runtime-сценария проверяют forced retirement с `MBR_CANCELLED` при обоих состояниях `FIX_DivideLootMorale` и полный new-voyage путь. RNG-сценарий сравнивает месяцы и следующее значение `rand()` с независимым эталонным циклом; дополнительно проверяются PassTime, OnNewMonth/ship-bell/MessageBox calls, banked share, gold/food, ResetPlayer и crew/cargo allocation. Engine boundary calls являются stubs: проверяется production control flow и порядок вызовов, но не внутренняя реализация engine-функций. End-to-end RNG parity при искусственной formatter failure отдельно не прогоняется.
- **TradeScreen prize panel:** настоящий `TradeScreen::Draw()` исполняет prize-panel block под test switch. Сценарии покрывают fleet sizes/prize index, crew branches, Keep/Sink warning, damage/upgrades, atomic legacy fallback, Pirate Day и отсутствие панели без prize.

CI #958 для PR #156 завершился успешно: Python/tool tests, localization tests, Russian catalogue validation, Linux/Arch build, native CTest **186/186** и Arch package build — passed. [CI #958](https://github.com/knightofflamingsword-beep/pirates-archlinux/actions/runs/52232507050).

CI и production-linked tests не подтверждают полный interactive game runtime или visual parity. Полный VisitMerchant scene entry, внутреннее поведение stubbed engine functions и end-to-end RNG parity после искусственной formatter failure не заявляются как проверенные.
