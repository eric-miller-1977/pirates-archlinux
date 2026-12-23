#include "core/StringTable.h"

#include <limits.h>
#include <new>
#include <string.h>

#include <string>
#include <utility>
#include <vector>

#include "core/AssetIndex.h"
#include "core/String.h"
#include "core/Thread.h"
#include "game/GameGlobals.h"

// The STBL file signature, "STBL".
static const DWORD STRING_TABLE_MAGIC = 0x4c425453;
static const unsigned int STRING_TABLE_BLOCK = 16;
static const unsigned int STRING_TABLE_KEY_HASH_SIZE = 101;

static bool ParseTsv(const std::string& input, std::vector<std::vector<std::string>>* rows) {
    std::string field;
    std::vector<std::string> row;
    bool quoted = false;
    size_t start = input.compare(0, 3, "\xEF\xBB\xBF") == 0 ? 3 : 0;

    for (size_t i = start; i < input.size(); i++) {
        char character = input[i];
        if (quoted) {
            if (character == '"') {
                if (i + 1 < input.size() && input[i + 1] == '"') {
                    field.push_back('"');
                    i++;
                } else {
                    quoted = false;
                }
            } else {
                field.push_back(character);
            }
        } else if (character == '"' && field.empty()) {
            quoted = true;
        } else if (character == '\t') {
            row.push_back(field);
            field.clear();
        } else if (character == '\n' || character == '\r') {
            if (character == '\r' && i + 1 < input.size() && input[i + 1] == '\n') {
                i++;
            }
            row.push_back(field);
            field.clear();
            if (row.size() != 1 || !row[0].empty()) {
                rows->push_back(std::move(row));
            }
            row.clear();
        } else {
            field.push_back(character);
        }
    }

    if (quoted) {
        return false;
    }
    if (!field.empty() || !row.empty()) {
        row.push_back(field);
        rows->push_back(std::move(row));
    }
    return true;
}

static bool ParseHash(const std::string& text, unsigned int* hash) {
    size_t start = 0;
    if (text.size() == 10 && text[0] == '0' && (text[1] == 'x' || text[1] == 'X')) {
        start = 2;
    }
    if (text.size() <= start || text.size() - start > 8) {
        return false;
    }

    unsigned int value = 0;
    for (size_t i = start; i < text.size(); i++) {
        const char character = text[i];
        unsigned int digit;
        if (character >= '0' && character <= '9') {
            digit = static_cast<unsigned int>(character - '0');
        } else if (character >= 'a' && character <= 'f') {
            digit = static_cast<unsigned int>(character - 'a' + 10);
        } else if (character >= 'A' && character <= 'F') {
            digit = static_cast<unsigned int>(character - 'A' + 10);
        } else {
            return false;
        }
        value = (value << 4) | digit;
    }

    *hash = value;
    return true;
}

static bool AppendCp1251(unsigned int codePoint, std::string* output) {
    static const unsigned int s_cp1251Special[] = {
        0x0402, 0x0403, 0x201A, 0x0453, 0x201E, 0x2026, 0x2020, 0x2021,
        0x20AC, 0x2030, 0x0409, 0x2039, 0x040A, 0x040C, 0x040B, 0x040F,
        0x0452, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014,
        0xFFFD, 0x2122, 0x0459, 0x203A, 0x045A, 0x045C, 0x045B, 0x045F,
        0x00A0, 0x040E, 0x045E, 0x0408, 0x00A4, 0x0490, 0x00A6, 0x00A7,
        0x0401, 0x00A9, 0x0404, 0x00AB, 0x00AC, 0x00AD, 0x00AE, 0x0407,
        0x00B0, 0x00B1, 0x0406, 0x0456, 0x0491, 0x00B5, 0x00B6, 0x00B7,
        0x0451, 0x2116, 0x0454, 0x00BB, 0x0458, 0x0405, 0x0455, 0x0457,
    };

    // The supplied 1C bitmap fonts have no separate glyphs for Ё/ё or typographic dashes.
    if (codePoint == 0x0401) {
        codePoint = 0x0415;
    } else if (codePoint == 0x0451) {
        codePoint = 0x0435;
    } else if (codePoint == 0x2013 || codePoint == 0x2014) {
        codePoint = '-';
    }

    if (codePoint == 0 || codePoint == 0xFFFD) {
        return false;
    }
    if (codePoint < 0x80) {
        output->push_back(static_cast<char>(codePoint));
        return true;
    }
    if (codePoint >= 0x0410 && codePoint <= 0x042F) {
        output->push_back(static_cast<char>(0xC0 + codePoint - 0x0410));
        return true;
    }
    if (codePoint >= 0x0430 && codePoint <= 0x044F) {
        output->push_back(static_cast<char>(0xE0 + codePoint - 0x0430));
        return true;
    }
    for (size_t i = 0; i < sizeof(s_cp1251Special) / sizeof(s_cp1251Special[0]); i++) {
        if (s_cp1251Special[i] == codePoint) {
            output->push_back(static_cast<char>(0x80 + i));
            return true;
        }
    }
    return false;
}

static bool Utf8ToCp1251(const std::string& input, std::string* output) {
    output->clear();
    output->reserve(input.size());

    for (size_t i = 0; i < input.size();) {
        const unsigned char first = static_cast<unsigned char>(input[i]);
        unsigned int codePoint;
        size_t continuationCount;
        unsigned int minimum;

        if (first < 0x80) {
            codePoint = first;
            continuationCount = 0;
            minimum = 0;
        } else if ((first & 0xE0) == 0xC0) {
            codePoint = first & 0x1F;
            continuationCount = 1;
            minimum = 0x80;
        } else if ((first & 0xF0) == 0xE0) {
            codePoint = first & 0x0F;
            continuationCount = 2;
            minimum = 0x800;
        } else if ((first & 0xF8) == 0xF0) {
            codePoint = first & 0x07;
            continuationCount = 3;
            minimum = 0x10000;
        } else {
            return false;
        }

        if (i + continuationCount >= input.size()) {
            return false;
        }
        for (size_t j = 1; j <= continuationCount; j++) {
            const unsigned char next = static_cast<unsigned char>(input[i + j]);
            if ((next & 0xC0) != 0x80) {
                return false;
            }
            codePoint = (codePoint << 6) | (next & 0x3F);
        }
        if (codePoint < minimum || codePoint > 0x10FFFF ||
            (codePoint >= 0xD800 && codePoint <= 0xDFFF)) {
            return false;
        }
        if (!AppendCp1251(codePoint, output)) {
            return false;
        }
        i += continuationCount + 1;
    }

    return true;
}

static int LoadCatalogue(const std::string& content,
                         std::unordered_map<unsigned int, std::string>* translations) {
    std::vector<std::vector<std::string>> rows;
    if (!ParseTsv(content, &rows) || rows.empty()) {
        return STE_BAD_FORMAT;
    }

    int hashColumn = -1;
    int translationColumn = -1;
    for (size_t i = 0; i < rows[0].size(); i++) {
        if (rows[0][i] == "hash") {
            hashColumn = static_cast<int>(i);
        } else if (rows[0][i] == "translation") {
            translationColumn = static_cast<int>(i);
        }
    }
    if (hashColumn < 0 || translationColumn < 0) {
        return STE_BAD_FORMAT;
    }

    const size_t lastRequiredColumn = static_cast<size_t>(
        hashColumn > translationColumn ? hashColumn : translationColumn);
    translations->reserve(rows.size() - 1);
    for (size_t i = 1; i < rows.size(); i++) {
        const std::vector<std::string>& row = rows[i];
        if (row.size() == 1 && row[0].empty()) {
            continue;
        }
        if (row.size() <= lastRequiredColumn) {
            return STE_BAD_FORMAT;
        }

        unsigned int hash;
        if (!ParseHash(row[hashColumn], &hash)) {
            return STE_BAD_HASH;
        }

        std::string translation;
        if (!Utf8ToCp1251(row[translationColumn], &translation)) {
            return STE_BAD_ENCODING;
        }
        if (!translations->emplace(hash, std::move(translation)).second) {
            return STE_DUPLICATE_HASH;
        }
    }

    return translations->empty() ? STE_BAD_FORMAT : STE_OK;
}

static int LoadDynamicCatalogue(const String* path,
                                  std::unordered_map<unsigned int, std::string>* translations) {
    std::string extraPath(path->m_chars);
    const size_t separator = extraPath.find_last_of("/\\");
    const size_t filename = separator == std::string::npos ? 0 : separator + 1;
    if (_stricmp(extraPath.c_str() + filename, "strings.tsv") != 0) {
        return STE_OK;
    }
    extraPath.replace(filename, std::string::npos, "strings-dynamic.tsv");

    AssetStream extraFile;
    if (extraFile.Open(extraPath.c_str(), FM_Read, FF_None, FILE_STREAM_BUFFER_SIZE) != 0) {
        return STE_OK;
    }
    const DWORD length = extraFile.GetLength();
    if (length == 0) {
        extraFile.Close();
        return STE_BAD_FORMAT;
    }
    std::string content(length, '\0');
    if (extraFile.Read(content.data(), length) != length) {
        extraFile.Close();
        return STE_READ_FAILED;
    }
    extraFile.Close();
    return LoadCatalogue(content, translations);
}

StringCacheSlot::StringCacheSlot(String text, DWORD lastUsed) : text(text), lastUsed(lastUsed) {
}

bool StringCacheSlot::operator==(const StringCacheSlot& other) const {
    return strcmp(text.m_chars, other.text.m_chars) == 0 && lastUsed == other.lastUsed;
}

StringTableCache::StringTableCache(int ownership) {
    slots.SetSize(STRING_TABLE_CACHE_SIZE);
    this->ownership = ownership;
}

// What an evicted slot's string becomes, by the cache's ownership rule.
static void ReleaseCachedText(int ownership, StringCacheSlot& removed) {
    switch (ownership) {
    case CO_DELETE:
        operator delete(removed.text.m_chars);
        break;
    case CO_DELETE_ARRAY:
        operator delete[](removed.text.m_chars);
        break;
    case CO_EMPTY:
        removed.text.Assign(String::EmptyChars(), g_emptyStringBlock.header.length);
        break;
    }
}

void StringTableCache::Clear() {
    for (unsigned int i = 0; i < slots.GetSize(); i++) {
        StringCacheSlot removed = slots.RemoveAt(i);
        ReleaseCachedText(ownership, removed);
    }
    indexToSlot.RemoveAll();
}

StringTable::StringTable() : m_cache(CO_NONE), m_block(NULL), m_keys(NULL), m_isUtf8Catalogue(false) {
    Close();
}

StringTable::~StringTable() {
    Close();
}

int StringTable::Open(const String* path, bool useBlockCache, bool makeCurrent) {
    Close();
    if (path->Length() == 0) {
        return STE_NO_PATH;
    }

    const int pathLength = path->Length();
    const bool utf8Catalogue = pathLength >= 4 && _stricmp(path->m_chars + pathLength - 4, ".tsv") == 0;

    g_fileMutex.Lock();
    int result;
    AssetStream* file = &m_file;
    if (file->Open(path->m_chars, FM_Read, FF_None, FILE_STREAM_BUFFER_SIZE) != 0) {
        result = STE_OPEN_FAILED;
    } else {
        m_path = path->m_chars;
        if (g_openStringTables == NULL) {
            g_openStringTables = new NiTArray<StringTable*>;
        }
        if (g_openStringTables == NULL) {
            result = STE_NO_MEMORY;
        } else {
            g_openStringTables->AddFirstEmpty(this);
            if (utf8Catalogue) {
                const DWORD length = file->GetLength();
                if (length == 0) {
                    result = STE_BAD_FORMAT;
                } else {
                    std::string content(length, '\0');
                    if (file->Read(content.data(), length) != length) {
                        result = STE_READ_FAILED;
                    } else {
                        result = LoadCatalogue(content, &m_translations);
                        if (result == STE_OK) {
                            result = LoadDynamicCatalogue(path, &m_translations);
                        }
                    }
                }
                m_isUtf8Catalogue = result == STE_OK;
            } else {
                result = ReadHeader();
                if (result == STE_OK) {
                    result = ReadIndex();
                    if (result == STE_OK) {
                        m_dataOffset = file->Seek(0, FILE_CURRENT);
                        if (useBlockCache) {
                            m_block = new NiTArray<String>(STRING_TABLE_BLOCK, 1);
                            if (m_block == NULL) {
                                result = STE_NO_MEMORY;
                            } else {
                                FillBlock(m_blockFirst);
                            }
                        }
                    }
                }
            }
            if (result == STE_OK && makeCurrent) {
                g_pStringTable = this;
            }
        }
    }
    ReleaseMutex(g_fileMutex.m_handle);
    if (result != STE_OK) {
        m_translations.clear();
        m_isUtf8Catalogue = false;
    }
    return result;
}

int StringTable::ReadHeader() {
    FileStream* file = &m_file;
    if (!file->IsOpen()) {
        return STE_OPEN_FAILED;
    }
    DWORD magic;
    if (file->Read(&magic, 4) != 4) {
        return STE_READ_FAILED;
    }
    if (magic != STRING_TABLE_MAGIC) {
        return STE_BAD_MAGIC;
    }
    bool failed = file->Read(&m_version, 4) != 4;
    failed |= file->Read(&m_language, 4) != 4;
    failed |= file->Read(&m_wideChars, 4) != 4;
    failed |= file->Read(&m_count, 4) != 4;
    failed |= file->Read(&m_entrySize, 4) != 4;
    failed |= file->Read(&m_indexSize, 4) != 4;
    return failed ? STE_READ_FAILED : STE_OK;
}

int StringTable::ReadIndex() {
    FileStream* file = &m_file;
    if (!file->IsOpen()) {
        return STE_OPEN_FAILED;
    }
    if (m_indexSize == 0) {
        return STE_OK;
    }
    m_keys = new NiTMap<unsigned int, unsigned int>(STRING_TABLE_KEY_HASH_SIZE);
    if (m_keys == NULL) {
        return STE_NO_MEMORY;
    }
    bool failed = false;
    for (unsigned int read = 0; read < m_indexSize; read += 8) {
        unsigned int keyHash;
        unsigned int index;
        failed = file->Read(&keyHash, 4) != 4;
        failed |= file->Read(&index, 4) != 4;
        if (failed) {
            break;
        }
        m_keys->SetAt(keyHash, index);
    }
    return failed ? STE_INDEX_READ_FAILED : STE_OK;
}

void StringTable::Close() {
    m_isUtf8Catalogue = false;
    m_translations.clear();
    m_version = 1;
    m_wideChars = 0;
    m_language = 6;
    m_cache.Clear();
    AssetStream* file = &m_file;
    file->Close();
    NiTArray<StringTable*>* tables = g_openStringTables;
    if (tables != NULL) {
        for (unsigned int i = 0; i < tables->GetAllocatedSize(); i++) {
            if (tables->GetAt(i) == this) {
                tables->RemoveAt(i);
                break;
            }
        }
        if (tables->GetEffectiveSize() == 0) {
            delete tables;
            g_openStringTables = NULL;
        }
    }
    m_path.Clear();
    if (m_block != NULL) {
        m_block->RemoveAll();
        if (m_block != NULL) {
            delete m_block;
            m_block = NULL;
        }
    }
    if (m_keys != NULL) {
        m_keys->RemoveAll();
        if (m_keys != NULL) {
            delete m_keys;
            m_keys = NULL;
        }
    }
    m_indexSize = 0;
    m_count = 0;
    m_entrySize = 0;
    m_blockFirst = 0;
    m_dataOffset = 0;
    if (g_pStringTable == this) {
        g_pStringTable = NULL;
    }
}

bool StringTable::Lookup(unsigned int keyHash, String* out) {
    if (m_isUtf8Catalogue) {
        const auto found = m_translations.find(keyHash);
        if (found == m_translations.end()) {
            return false;
        }
        out->Assign(found->second.c_str(), static_cast<int>(found->second.size()));
        return true;
    }

    unsigned int index = keyHash;
    if (m_keys != NULL && !m_keys->GetAt(keyHash, index)) {
        return false;
    }
    if (m_cache.Find(index, out)) {
        return true;
    }
    bool found;
    if (m_block != NULL) {
        found = GetFromBlock(index, out);
    } else {
        found = ReadEntry(index, out);
    }
    if (found) {
        m_cache.Insert(index, out);
    }
    return found;
}

bool StringTable::ReadEntry(unsigned int index, String* out) {
    bool ok = false;
    g_fileMutex.Lock();
    FileStream* file = &m_file;
    if (file->IsOpen() && index < m_count) {
        const DWORD fileLength = file->GetLength();
        const unsigned long long dataOffset = m_dataOffset;
        const unsigned long long entryStride = (unsigned long long)m_entrySize + sizeof(int);

        // Entry offsets are derived from file-controlled header fields. Bound the calculation before multiplying.
        if (dataOffset <= fileLength) {
            const unsigned long long remainingData = fileLength - dataOffset;
            if ((unsigned long long)index <= remainingData / entryStride) {
                const unsigned long long entryOffset = dataOffset + (unsigned long long)index * entryStride;
                if (entryOffset <= fileLength && entryOffset <= (unsigned long long)INT_MAX) {
                    const DWORD position = file->Seek((LONG)entryOffset, FILE_BEGIN);
                    if (position == (DWORD)entryOffset && fileLength - position >= sizeof(int)) {
                        int length = 0;
                        if (file->Read(&length, sizeof(length)) == sizeof(length) && length >= 0 &&
                            length < INT_MAX) {
                            // The fixed STBL slot size is in bytes, while a wide length counts UTF-16 code units.
                            const unsigned int bytesPerFileCharacter = m_wideChars ? 2u : 1u;
                            const unsigned long long payloadBytes =
                                (unsigned long long)(unsigned int)length * bytesPerFileCharacter;
                            const DWORD payloadPosition = position + sizeof(length);
                            const DWORD remainingFileBytes = fileLength - payloadPosition;

                            // BasicString::CapacityFor rounds to 32-byte blocks and Reallocate adds a terminator
                            // and the string header. Check those calculations in a wide type before GetBuffer.
                            const unsigned long long allocationUnitSize =
                                m_wideChars ? sizeof(wchar_t) : sizeof(char);
                            const unsigned long long rawCapacityBytes =
                                ((unsigned long long)(unsigned int)length + 1ULL) * allocationUnitSize;
                            const unsigned long long sizeMax = (unsigned long long)static_cast<size_t>(-1);

                            // Validate BasicString's 32-bit CapacityFor calculation before testing the file
                            // bounds, so extreme lengths are rejected without reaching GetBuffer.
                            if (rawCapacityBytes <= (unsigned long long)UINT_MAX - 31ULL) {
                                const unsigned long long roundedCapacityBytes = (rawCapacityBytes + 31ULL) & ~31ULL;
                                const unsigned long long capacity = roundedCapacityBytes / allocationUnitSize - 1ULL;
                                const unsigned long long allocationBytes =
                                    (capacity + 1ULL) * allocationUnitSize + sizeof(string);
                                if (capacity < INT_MAX && allocationBytes <= sizeMax &&
                                    payloadBytes <= m_entrySize && payloadBytes <= remainingFileBytes) {
                                    if (length == 0) {
                                        out->Clear();
                                        ok = true;
                                    } else if (!m_wideChars) {
                                        char* buffer = out->GetBuffer(length);
                                        const DWORD bytesRead = file->Read(buffer, (DWORD)payloadBytes);
                                        if (bytesRead == 0) {
                                            out->Clear();
                                        } else {
                                            out->ReleaseBuffer((int)bytesRead);
                                        }
                                        ok = bytesRead == (DWORD)payloadBytes;
                                    } else {
                                        WideString wide;
                                        wchar_t* buffer = wide.GetBuffer(length);
                                        const DWORD bytesRead = file->Read(buffer, (DWORD)payloadBytes);
                                        const int charactersRead = (int)(bytesRead / sizeof(wchar_t));
                                        if (charactersRead == 0) {
                                            wide.Clear();
                                        } else {
                                            wide.ReleaseBuffer(charactersRead);
                                        }
                                        out->AssignWide(wide.m_chars);
                                        ok = bytesRead == (DWORD)payloadBytes;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    ReleaseMutex(g_fileMutex.m_handle);
    return ok;
}

bool StringTable::GetFromBlock(unsigned int index, String* out) {
    bool refilled = false;
    if (m_block != NULL) {
#ifdef PIRATES_BUGFIX
        // An entry already in the block is found too, not only one the block was just refilled for.
        refilled = true;
#endif
        if (index < m_blockFirst || index >= m_blockFirst + STRING_TABLE_BLOCK) {
            refilled = FillBlock(index);
        }
        *out = m_block->GetAt(index - m_blockFirst);
    }
    return refilled;
}

bool StringTable::FillBlock(unsigned int index) {
    bool ok = false;
    String text;
    if (m_block != NULL) {
        m_blockFirst = index - index % STRING_TABLE_BLOCK;
        ok = true;
        for (unsigned int i = 0; i < STRING_TABLE_BLOCK && m_blockFirst + i < m_count; i++) {
            ok = ReadEntry(m_blockFirst + i, &text);
            m_block->SetAt(i, text);
            if (!ok) {
                break;
            }
        }
    }
    return ok;
}

// Closes every string table's file and keeps the file mutex until ResumeStringTables.
void SuspendStringTables() {
    if (g_openStringTables != NULL) {
        g_fileMutex.Lock();
        for (unsigned int i = 0; i < g_openStringTables->GetSize(); i++) {
            FileStream* file = &g_openStringTables->GetAt(i)->m_file;
            file->Close();
        }
    }
}

void ResumeStringTables() {
    if (g_openStringTables != NULL) {
        for (unsigned int i = 0; i < g_openStringTables->GetSize(); i++) {
            StringTable* table = g_openStringTables->GetAt(i);
            FileStream* file = &table->m_file;
            file->Open(table->m_path.m_chars, FM_Read, FF_None, FILE_STREAM_BUFFER_SIZE);
        }
        ReleaseMutex(g_fileMutex.m_handle);
    }
}

bool StringTableCache::Find(unsigned int index, String* out) {
    unsigned int slot;
    if (!indexToSlot.GetAt(index, slot)) {
        return false;
    }
    slots.GetBase()[slot].lastUsed = GetTickCount();
    *out = slots.GetAt(slot).text;
    return true;
}

void StringTableCache::Insert(unsigned int index, const String* text) {
    unsigned int slot = EvictOldest();
    slots.SetAt(slot, StringCacheSlot(*text, GetTickCount()));
    indexToSlot.SetAt(index, slot);
}

// When the cache is full, frees the slot read longest ago and returns it; else returns the next unused slot.
unsigned int StringTableCache::EvictOldest() {
    unsigned int slot = slots.GetSize();
    if (slot != STRING_TABLE_CACHE_SIZE) {
        return slot;
    }
    DWORD now = GetTickCount();
    DWORD oldest = 0;
    slot = 0;
    for (unsigned int i = 0; i < slots.GetSize(); i++) {
        DWORD age = now - slots.GetAt(i).lastUsed;
        if (age >= oldest) {
            oldest = age;
            slot = i;
        }
    }
    {
        StringCacheSlot removed = slots.RemoveAt(slot);
        ReleaseCachedText(ownership, removed);
    }
    NiTMapIterator pos = indexToSlot.GetFirstPos();
    while (pos != NULL) {
        unsigned int index;
        unsigned int value;
        indexToSlot.GetNext(pos, index, value);
        if (value == slot) {
            indexToSlot.RemoveAt(index);
            break;
        }
    }
    return slot;
}
