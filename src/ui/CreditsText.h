#pragma once

#ifdef PIRATES_MODERN

#include "core/Utf8Text.h"

#include <cstddef>
#include <string_view>

// Load credits as UTF-8 when possible, preserving the legacy text reader for
// other language resources that still use a single-byte code page.
template <typename Lines, typename Line, typename Utf8Reader, typename LegacyReader>
bool ReadCreditsTextLines(
    Lines* lines,
    const char* path,
    Utf8Reader readUtf8,
    LegacyReader readLegacy)
{
    lines->RemoveAll();

    Utf8Text document;
    if (!readUtf8(path, document)) {
        readLegacy(lines, path, true);
        return false;
    }

    const std::string_view bytes = document.Bytes();
    std::size_t lineStart = 0;
    while (lineStart < bytes.size()) {
        const std::size_t newline = bytes.find('\n', lineStart);
        const bool hasNewline = newline != std::string_view::npos;
        const std::size_t lineEnd = hasNewline ? newline : bytes.size();
        std::size_t textStart = lineStart;
        std::size_t textEnd = lineEnd;

        // Match TextFileStream::ReadLine's trimming of carriage returns and line feeds.
        while (textStart < textEnd && (bytes[textStart] == '\r' || bytes[textStart] == '\n')) {
            ++textStart;
        }
        while (textEnd > textStart && (bytes[textEnd - 1] == '\r' || bytes[textEnd - 1] == '\n')) {
            --textEnd;
        }

        Line line(bytes.data() + textStart, static_cast<int>(textEnd - textStart));
        line.Unescape();
        lines->Add(line);

        if (!hasNewline) {
            break;
        }
        lineStart = newline + 1;
    }

    return true;
}

#endif // PIRATES_MODERN
