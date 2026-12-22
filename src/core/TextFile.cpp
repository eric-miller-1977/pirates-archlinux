#include "core/TextFile.h"

#include <string.h>
#include <wchar.h>

#include "core/AssetIndex.h"
#include "core/String.h"

// Reads the rest of a text file into lines, one String per line; returns the length of the longest line.
unsigned int ReadTextLines(NiTArray<String>* lines, TextFileStream* file, bool unescape) {
    String line;
    unsigned int longest = 0;
    lines->RemoveAll();
    if (file->IsOpen()) {
        while (file->Seek(0, FILE_CURRENT) < file->GetLength()) {
            if (file->m_bWide == 1) {
                WideString wideLine;
                file->ReadLineWide(&wideLine);
                line.AssignWide(wideLine.m_chars);
            } else {
                file->ReadLine(&line);
            }
            if (unescape) {
                line.Unescape();
            }
            if ((unsigned int)line.Length() > longest) {
                longest = line.Length();
            }
            lines->Add(line);
        }
    }
    return longest;
}

unsigned int ReadTextAssetLines(NiTArray<String>* lines, const char* path, bool unescape) {
    unsigned int longest = 0;
    TextFileStream file;
    if (file.OpenText(path, FM_Read, FF_None, 0) == FR_Ok) {
        longest = ReadTextLines(lines, &file, unescape);
        file.Close();
    }
    return longest;
}

// ---- Text files

TextFileStream::~TextFileStream() {
}

int TextFileStream::Close() {
    m_text.Free();
    m_wideText.Free();
    m_bUtf8 = 0;
    return AssetStream::Close();
}

// In characters: of the text held when reading, of what has been written otherwise.
DWORD TextFileStream::GetLength() {
    if (GetMode() == FM_Read) {
        if (m_bWide == 0) {
            return m_text.Length();
        }
        return m_wideText.Length();
    }
    DWORD end = m_entry != NULL ? m_entry->size : FileStream::GetLength();
    return (end - m_textStart) / ((m_bWide != 0) + 1);
}

// Positions the stream over the raw bytes; a pack entry's position is clamped to it.
static void SeekRawText(TextFileStream* file, int offset) {
    AssetEntry* entry = file->m_entry;
    if (entry != NULL) {
        if (offset <= 0) {
            offset = 0;
        } else if ((unsigned int)offset > entry->size) {
            offset = entry->size;
        }
        entry->position = offset;
    } else {
        file->FileStream::Seek(offset, FILE_BEGIN);
    }
}

static DWORD ReadRawText(TextFileStream* file, void* dest, DWORD count) {
    AssetEntry* entry = file->m_entry;
    if (entry != NULL) {
        return file->m_archive->ReadEntry(count, entry, dest);
    }
    return file->FileStream::Read(dest, count);
}

void TextFileStream::DetectEncoding() {
    m_bUtf8 = 0;
    unsigned char bom[4] = { 0xCC, 0xCC, 0xCC, 0xCC };
    ReadRawText(this, bom, sizeof(bom));
    if (bom[0] == 0xEF) {
        if (bom[1] == 0xBB && bom[2] == 0xBF) {
#ifdef PIRATES_BUGFIX
            // A UTF-8 mark: decode to the game's single-byte English character map.
            m_bWide = 0;
            m_bUtf8 = 1;
#else
            m_bWide = 1;
#endif
            SeekRawText(this, 3);
            return;
        }
    } else if ((bom[0] == 0xFF && bom[1] == 0xFE) || (bom[0] == 0xFE && bom[1] == 0xFF)) {
        m_bWide = 1;
        SeekRawText(this, 2);
        return;
    } else if (bom[0] == 0x00 && bom[1] == 0x00 && bom[2] == 0xFE && bom[3] == 0xFF) {
        m_bWide = 1;
        AssetStream::Seek(4, FILE_BEGIN);
        return;
    }
    m_bWide = 0;
    SeekRawText(this, 0);
}

// Converts a BOM-marked UTF-8 text buffer to the Windows-1252 bytes used by the
// original English bitmap fonts. The first pass validates the entire input so a bad
// sequence never leaves a half-converted buffer.
static bool DecodeUtf8ToWindows1252(char* text, size_t byteCount, size_t* outputLength) {
    if (outputLength == NULL || (text == NULL && byteCount != 0)) {
        return false;
    }

    const auto nextCodePoint = [text, byteCount](size_t* position, unsigned int* codePoint) -> bool {
        if (position == NULL || codePoint == NULL || *position >= byteCount) {
            return false;
        }
        const unsigned char first = (unsigned char)text[(*position)++];
        if (first <= 0x7f) {
            *codePoint = first;
            return true;
        }
        if (first >= 0xc2 && first <= 0xdf) {
            if (*position >= byteCount) {
                return false;
            }
            const unsigned char second = (unsigned char)text[(*position)++];
            if ((second & 0xc0) != 0x80) {
                return false;
            }
            *codePoint = ((first & 0x1f) << 6) | (second & 0x3f);
            return true;
        }
        if (first >= 0xe0 && first <= 0xef) {
            if (byteCount - *position < 2) {
                return false;
            }
            const unsigned char second = (unsigned char)text[(*position)++];
            const unsigned char third = (unsigned char)text[(*position)++];
            if ((second & 0xc0) != 0x80 || (third & 0xc0) != 0x80
                || (first == 0xe0 && second < 0xa0) || (first == 0xed && second >= 0xa0)) {
                return false;
            }
            *codePoint = ((first & 0x0f) << 12) | ((second & 0x3f) << 6) | (third & 0x3f);
            return true;
        }
        // Four-byte UTF-8 code points and malformed lead bytes have no Windows-1252 glyph.
        return false;
    };

    const auto toWindows1252 = [](unsigned int codePoint, unsigned char* value) -> bool {
        if (value == NULL) {
            return false;
        }
        if (codePoint <= 0x7f || (codePoint >= 0xa0 && codePoint <= 0xff)) {
            *value = (unsigned char)codePoint;
            return true;
        }
        switch (codePoint) {
        case 0x20ac: *value = 0x80; return true;
        case 0x201a: *value = 0x82; return true;
        case 0x0192: *value = 0x83; return true;
        case 0x201e: *value = 0x84; return true;
        case 0x2026: *value = 0x85; return true;
        case 0x2020: *value = 0x86; return true;
        case 0x2021: *value = 0x87; return true;
        case 0x02c6: *value = 0x88; return true;
        case 0x2030: *value = 0x89; return true;
        case 0x0160: *value = 0x8a; return true;
        case 0x2039: *value = 0x8b; return true;
        case 0x0152: *value = 0x8c; return true;
        case 0x017d: *value = 0x8e; return true;
        case 0x2018: *value = 0x91; return true;
        case 0x2019: *value = 0x92; return true;
        case 0x201c: *value = 0x93; return true;
        case 0x201d: *value = 0x94; return true;
        case 0x2022: *value = 0x95; return true;
        case 0x2013: *value = 0x96; return true;
        case 0x2014: *value = 0x97; return true;
        case 0x02dc: *value = 0x98; return true;
        case 0x2122: *value = 0x99; return true;
        case 0x0161: *value = 0x9a; return true;
        case 0x203a: *value = 0x9b; return true;
        case 0x0153: *value = 0x9c; return true;
        case 0x017e: *value = 0x9e; return true;
        case 0x0178: *value = 0x9f; return true;
        default: return false;
        }
    };

    size_t readPosition = 0;
    size_t decodedSize = 0;
    while (readPosition < byteCount) {
        unsigned int codePoint = 0;
        unsigned char value = 0;
        if (!nextCodePoint(&readPosition, &codePoint) || !toWindows1252(codePoint, &value)) {
            return false;
        }
        ++decodedSize;
    }

    readPosition = 0;
    size_t writePosition = 0;
    while (readPosition < byteCount) {
        unsigned int codePoint = 0;
        unsigned char value = 0;
        nextCodePoint(&readPosition, &codePoint);
        toWindows1252(codePoint, &value);
        text[writePosition++] = (char)value;
    }
    *outputLength = decodedSize;
    return true;
}

void TextFileStream::LoadText() {
    if (AssetStream::GetLength() == 0) {
        m_readPos = 0;
        return;
    }
    DWORD byteCount = AssetStream::GetLength() - m_textStart;
    SeekRawText(this, m_textStart);
    if (m_bWide == 0) {
        char* text = m_text.GetBuffer(byteCount);
        ReadRawText(this, text, byteCount);
        size_t decodedLength = 0;
        if (m_bUtf8 && DecodeUtf8ToWindows1252(text, byteCount, &decodedLength)) {
            m_text.ReleaseBuffer(static_cast<int>(decodedLength));
        } else {
            // Keep the original bytes if the UTF-8 sequence or its character set is unsupported.
            m_text.ReleaseBuffer(byteCount);
        }
    } else {
        int count = byteCount >> 1;
        ReadRawText(this, m_wideText.GetBuffer(count), byteCount);
        m_wideText.ReleaseBuffer(count);
    }
    m_readPos = 0;
}

DWORD TextFileStream::Seek(LONG distance, DWORD method) {
    if (GetMode() != FM_Read) {
        if (m_bWide) {
            distance *= 2;
        }
        if (method == FILE_BEGIN) {
            distance += m_textStart;
        }
        DWORD position;
        if (m_entry != NULL) {
            position = m_entry->Seek(distance, method);
        } else {
            position = FileStream::Seek(distance, method);
        }
        position -= m_textStart;
        if (m_bWide) {
            position >>= 1;
        }
        return position;
    }
    if (distance == 0 && method == FILE_CURRENT) {
        return m_readPos;
    }
    DWORD length = m_bWide == 0 ? m_text.Length() : m_wideText.Length();
    switch (method) {
    case FILE_BEGIN:
        if (distance <= 0) {
            m_readPos = 0;
        } else if ((DWORD)distance > length) {
            m_readPos = length;
        } else {
            m_readPos = distance;
        }
        break;
    case FILE_CURRENT:
        if (distance > 0) {
            distance += m_readPos;
            if ((DWORD)distance > length) {
                m_readPos = length;
            } else {
                m_readPos = distance;
            }
        } else if ((DWORD)-distance > (DWORD)m_readPos) {
            m_readPos = 0;
        } else {
            m_readPos += distance;
        }
        break;
    case FILE_END:
        if (distance >= 0) {
            m_readPos = length;
        } else if ((DWORD)-distance > length) {
            m_readPos = 0;
        } else {
            m_readPos = length + distance;
        }
        break;
    }
    return m_readPos;
}

int TextFileStream::ReadLineNarrow(String* line) {
    if (m_bWide != 1) {
        return ReadLine(line);
    }
    WideString wideLine;
    int result = ReadLineWide(&wideLine);
    line->AssignWide(wideLine.m_chars, 0, wideLine.m_chars != NULL ? wcslen(wideLine.m_chars) : 0);
    return result;
}

int TextFileStream::ReadLine(String* line) {
    if (m_bWide != 0) {
        return 0;
    }
    String* text = line;
    if (GetMode() == FM_Read) {
        int end = m_text.Find('\n', m_readPos);
        if (end == -1) {
            end = m_text.Length();
        }
        String part = m_text.Mid(m_readPos, end - m_readPos);
        *text = part;
        m_readPos = end + 1;
        if ((DWORD)m_readPos > GetLength()) {
            m_readPos = GetLength();
        }
    } else {
        if (text->Length() != 0) {
            text->m_chars[0] = '\0';
            text->Header()->length = 0;
        }
        char c;
        bool failed;
        do {
            failed = !ReadChar(&c);
            if (!failed) {
                text->AppendChar(c);
            }
        } while (c != '\n' && !failed);
    }
    text->TrimStart("\r\n");
    text->TrimEnd("\r\n");
    return text->Length();
}

int TextFileStream::ReadLineWide(WideString* line) {
    if (m_bWide != 1) {
        return 0;
    }
    WideString* text = line;
    if (GetMode() == FM_Read) {
        int end;
        const wchar_t* newline;
        if (m_readPos >= m_wideText.Length() || m_readPos < 0
            || (newline = wcschr(m_wideText.m_chars + m_readPos, L'\n')) == NULL
            || (end = newline - m_wideText.m_chars) == -1) {
            end = m_wideText.Length();
        }
        *text = m_wideText.Mid(m_readPos, end - m_readPos);
        m_readPos = end + 1;
        if ((DWORD)m_readPos > GetLength()) {
            m_readPos = GetLength();
        }
    } else {
        if (text->Length() != 0) {
            text->m_chars[0] = 0;
            text->Header()->length = 0;
        }
        wchar_t c;
        bool failed;
        do {
            failed = !ReadWideChar(&c);
            if (!failed) {
                text->AppendChar(c);
            }
        } while (c != L'\n' && !failed);
    }
    text->TrimStart(L"\r\n");
    text->TrimEnd(L"\r\n");
    return text->Length();
}

DWORD TextFileStream::Read(void* dest, DWORD count) {
    if (count == 0) {
        return 0;
    }
    if (GetMode() == FM_Read) {
        if (m_bWide == 0) {
            DWORD available = m_text.Length() - m_readPos;
            if (count > available) {
                count = available;
            }
            if (count != 0) {
                memcpy(dest, m_text.m_chars + m_readPos, count);
            }
        } else {
            DWORD available = m_wideText.Length() - m_readPos;
            if (count > available) {
                count = available;
            }
            if (count != 0) {
                memcpy(dest, m_wideText.m_chars + m_readPos, count * sizeof(wchar_t));
            }
        }
        m_readPos += count;
        return count;
    }
    DWORD bytesRead = ReadRawText(this, dest, count * ((m_bWide != 0) + 1));
    return bytesRead / ((m_bWide != 0) + 1);
}

int TextFileStream::WriteLine(String* line) {
    if (m_bWide != 1) {
        return WriteNarrowLine(line);
    }
    WideString wideLine;
    wideLine.AssignNarrow(line->m_chars, 0, line->m_chars != NULL ? strlen(line->m_chars) : 0);
    return WriteWideLine(&wideLine);
}

int TextFileStream::WriteNarrowLine(String* line) {
    if (m_bWide != 0) {
        return 0;
    }
    String* text = line;
    int length = text->Length();
    text->Unlock();
    int written = Write(text->m_chars, length);
    Write("\r\n", 2);
    return written;
}

int TextFileStream::WriteWideLine(WideString* line) {
    if (m_bWide != 1) {
        return 0;
    }
    WideString* text = line;
    int length = text->Length();
    text->Unlock();
    int written = Write(text->m_chars, length);
    Write(L"\r\n", 2);
    return written;
}

DWORD TextFileStream::Write(const void* data, DWORD count) {
    if (count == 0) {
        return 0;
    }
    if (m_bWide == 0) {
        return FileStream::Write(data, count);
    }
    return FileStream::Write(data, count * 2) >> 1;
}

bool TextFileStream::ReadCharNarrow(char* c) {
    if (m_bWide != 1) {
        return ReadChar(c);
    }
    wchar_t wc;
    bool read = ReadWideChar(&wc);
    if (read) {
        wchar_t single = wc;
        String narrow;
        narrow.AssignWide(&single, 0, single != 0);
        *c = narrow.m_chars[0];
    }
    return read;
}

bool TextFileStream::ReadChar(char* c) {
    *c = '\0';
    if (m_bWide != 0) {
        return false;
    }
    if (GetMode() == FM_Read) {
        if ((DWORD)m_readPos < (DWORD)m_text.Length()) {
            *c = m_text.m_chars[m_readPos++];
            return true;
        }
        return false;
    }
    if (ReadRawText(this, c, 1) == 1) {
        return true;
    }
    *c = '\0';
    return false;
}

bool TextFileStream::ReadWideChar(wchar_t* c) {
    *c = 0;
    if (m_bWide != 1) {
        return false;
    }
    if (GetMode() == FM_Read) {
        // Bounded by the 8-bit text's length, which is 0 for a UTF-16 file: in memory this never reads.
        if ((DWORD)m_readPos < (DWORD)m_text.Length()) {
            *c = m_wideText.m_chars[m_readPos++];
            return true;
        }
        return false;
    }
    if (ReadRawText(this, c, sizeof(wchar_t)) == sizeof(wchar_t)) {
        return true;
    }
    *c = 0;
    return false;
}

static void StepBackText(TextFileStream* file) {
    if (file->GetMode() == FM_Read) {
        if (file->m_readPos != 0) {
            --file->m_readPos;
        }
    } else {
        file->Seek(-1, FILE_CURRENT);
    }
}

void TextFileStream::UnreadChar(char c) {
    if (m_bWide == 1) {
        WideString wideChar;
        wideChar.AssignNarrow(&c, 0, c != '\0');
        if (wideChar.m_chars[0] != 0 && m_bWide == 1) {
            StepBackText(this);
        }
    } else if (c != '\0' && m_bWide == 0) {
        StepBackText(this);
    }
}
