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
    return AssetStream::Close();
}

// In characters: of the text held when reading, of what has been written otherwise.
DWORD TextFileStream::GetLength() {
#ifdef PIRATES_BUGFIX
    if (m_bWide < 0) {
        return 0;
    }
#endif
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

// Reads an exact byte range, accepting short positive reads but rejecting EOF or I/O failure.
#ifdef PIRATES_BUGFIX
static bool ReadRawTextFully(TextFileStream* file, void* dest, DWORD count) {
    unsigned char* cursor = (unsigned char*)dest;
    DWORD done = 0;
    while (done < count) {
        DWORD remaining = count - done;
        DWORD read = ReadRawText(file, cursor + done, remaining);
        if (read == 0 || read > remaining) {
            return false;
        }
        done += read;
    }
    return true;
}

// A failed or unsupported load leaves neither representation exposing partial text.
static void InvalidateTextLoad(TextFileStream* file) {
    file->m_text.Free();
    file->m_wideText.Free();
    file->m_readPos = 0;
    file->m_bWide = -1;
}
#endif

#ifdef PIRATES_BUGFIX
void TextFileStream::DetectEncoding() {
    unsigned char bom[4] = { 0, 0, 0, 0 };
    DWORD length = AssetStream::GetLength();
    DWORD probeBytes = length < sizeof(bom) ? length : sizeof(bom);

    m_text.Free();
    m_wideText.Free();
    m_readPos = 0;
    m_bWide = 0;
    SeekRawText(this, 0);

    // Probe only bytes that belong to the file, and do not classify a partial/failed probe.
    if (!ReadRawTextFully(this, bom, probeBytes)) {
        InvalidateTextLoad(this);
        return;
    }

    // Test UTF-32 before UTF-16: both UTF-32 marks begin with a UTF-16 mark.
    if (probeBytes >= 4
        && ((bom[0] == 0xFF && bom[1] == 0xFE && bom[2] == 0x00 && bom[3] == 0x00)
            || (bom[0] == 0x00 && bom[1] == 0x00 && bom[2] == 0xFE && bom[3] == 0xFF))) {
        InvalidateTextLoad(this);
        return;
    }

    if (probeBytes >= 3 && bom[0] == 0xEF && bom[1] == 0xBB && bom[2] == 0xBF) {
        m_bWide = 0;
        SeekRawText(this, 3);
        return;
    }

    // This reader has no byte-swap path: reject UTF-16 BE rather than misdecode it as LE.
    if (probeBytes >= 2 && bom[0] == 0xFE && bom[1] == 0xFF) {
        InvalidateTextLoad(this);
        return;
    }
    if (probeBytes >= 2 && bom[0] == 0xFF && bom[1] == 0xFE) {
        m_bWide = 1;
        SeekRawText(this, 2);
        return;
    }

    m_bWide = 0;
    SeekRawText(this, 0);
}

void TextFileStream::LoadText() {
    if (m_bWide != 0 && m_bWide != 1) {
        InvalidateTextLoad(this);
        return;
    }

    DWORD fileLength = AssetStream::GetLength();
    if (m_textStart < 0 || (DWORD)m_textStart > fileLength) {
        InvalidateTextLoad(this);
        return;
    }

    DWORD byteCount = fileLength - (DWORD)m_textStart;
    // The target's wchar_t is a 16-bit UTF-16 code unit. Reject odd payloads before allocating.
    if ((m_bWide == 1 && (byteCount & 1) != 0) || byteCount > 0x7FFFFFFFu) {
        InvalidateTextLoad(this);
        return;
    }

    SeekRawText(this, m_textStart);
    if (m_bWide == 0) {
        String loadedText;
        if (byteCount != 0) {
            char* buffer = loadedText.GetBuffer((int)byteCount);
            if (!ReadRawTextFully(this, buffer, byteCount)) {
                InvalidateTextLoad(this);
                return;
            }
            loadedText.ReleaseBuffer((int)byteCount);
        }
        m_text = loadedText;
        m_wideText.Free();
    } else {
        DWORD wideCount = byteCount / 2;
        WideString loadedText;
        if (wideCount != 0) {
            wchar_t* buffer = loadedText.GetBuffer((int)wideCount);
            if (!ReadRawTextFully(this, buffer, byteCount)) {
                InvalidateTextLoad(this);
                return;
            }
            loadedText.ReleaseBuffer((int)wideCount);
        }
        m_wideText = loadedText;
        m_text.Free();
    }
    m_readPos = 0;
}
#else
void TextFileStream::DetectEncoding() {
    unsigned char bom[4] = { 0xCC, 0xCC, 0xCC, 0xCC };
    ReadRawText(this, bom, sizeof(bom));
    if (bom[0] == 0xEF) {
        if (bom[1] == 0xBB && bom[2] == 0xBF) {
#ifdef PIRATES_BUGFIX
            // A UTF-8 mark: the text is 8-bit, not UTF-16.
            m_bWide = 0;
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

void TextFileStream::LoadText() {
    if (AssetStream::GetLength() == 0) {
        m_readPos = 0;
        return;
    }
    DWORD byteCount = AssetStream::GetLength() - m_textStart;
    SeekRawText(this, m_textStart);
    if (m_bWide == 0) {
        ReadRawText(this, m_text.GetBuffer(byteCount), byteCount);
        m_text.ReleaseBuffer(byteCount);
    } else {
        int count = byteCount >> 1;
        ReadRawText(this, m_wideText.GetBuffer(count), byteCount);
        m_wideText.ReleaseBuffer(count);
    }
    m_readPos = 0;
}
#endif


DWORD TextFileStream::Seek(LONG distance, DWORD method) {
#ifdef PIRATES_BUGFIX
    if (m_bWide < 0) {
        return 0;
    }
#endif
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
#ifdef PIRATES_BUGFIX
    if (m_bWide < 0) {
        return 0;
    }
#endif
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
#ifdef PIRATES_BUGFIX
    if (m_bWide < 0) {
        return 0;
    }
#endif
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
        // The in-memory cursor indexes UTF-16 code units in the wide buffer.
        if (m_readPos >= 0 && m_readPos < m_wideText.Length()) {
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
