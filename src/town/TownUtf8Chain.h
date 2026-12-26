#pragma once

#include <cstddef>
#include <cstring>
#include <functional>
#include <initializer_list>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

#include "core/TextFormat.h"
#include "core/TextWrap.h"
#include "game/GameGlobals.h"

#ifdef PIRATES_MODERN
#include "core/Utf8FormatBuffer.h"
#include "core/Utf8FormatName.h"
#endif

// A small, town-only adapter for composing one logical formatter chain. The
// legacy calls are captured as text-only callbacks. If any UTF-8 conversion,
// token lookup, append or wrap fails, Publish() replays those callbacks from
// the chain's first SetText. Gameplay mutations, RNG and scene transitions
// remain in the caller and are never captured or replayed here.
class TownUtf8Chain {
public:
    struct Argument {
#ifdef PIRATES_MODERN
        std::optional<Utf8FormatArgument> value;

        static Argument Number(int number) {
            return {Utf8FormatArgument::Number(number)};
        }
        static Argument Character(char32_t character) {
            return {Utf8FormatArgument::Character(character)};
        }
        static Argument ListIndex(std::size_t index) {
            return {Utf8FormatArgument::ListIndex(index)};
        }
        static Argument Name(const NameRecord& record) {
            return {Utf8FormatName::TryCreate(record)};
        }
#else
        static Argument Number(int) { return {}; }
        static Argument Character(char32_t) { return {}; }
        static Argument ListIndex(std::size_t) { return {}; }
        static Argument Name(const NameRecord&) { return {}; }
#endif
    };

    TownUtf8Chain() {
#ifdef PIRATES_MODERN
        m_utf8Enabled = g_textFormatter.m_language == LANGUAGE_RUSSIAN;
#endif
        m_staging[0] = '\0';
    }

    template <class LegacyCall>
    void SetLiteral(const char* source, LegacyCall legacyCall) {
        StartSet(std::function<void()>(legacyCall));
#ifdef PIRATES_MODERN
        if (CanStage()) {
            Utf8Text formatted;
            if (!g_textFormatter.FormatUtf8Literal(source, &formatted) ||
                !CopyUtf8TextToBuffer(formatted, m_staging, sizeof(m_staging))) {
                m_failed = true;
            }
        }
#else
        (void)source;
#endif
    }

    template <class LegacyCall>
    void SetTokens(const char* source, std::initializer_list<Argument> arguments,
                   LegacyCall legacyCall) {
        StartSet(std::function<void()>(legacyCall));
#ifdef PIRATES_MODERN
        if (CanStage()) {
            Format(source, arguments, false);
        }
#else
        (void)source;
        (void)arguments;
#endif
    }

    template <class LegacyCall>
    void AppendLiteral(const char* source, LegacyCall legacyCall) {
        StartAppend(std::function<void()>(legacyCall));
#ifdef PIRATES_MODERN
        if (CanStage()) {
            Utf8Text formatted;
            if (!g_textFormatter.FormatUtf8Literal(source, &formatted) ||
                !AppendUtf8TextToBuffer(formatted, m_staging, sizeof(m_staging))) {
                m_failed = true;
            }
        }
#else
        (void)source;
#endif
    }

    template <class LegacyCall>
    void AppendTokens(const char* source, std::initializer_list<Argument> arguments,
                      LegacyCall legacyCall) {
        StartAppend(std::function<void()>(legacyCall));
#ifdef PIRATES_MODERN
        if (CanStage()) {
            Format(source, arguments, true);
        }
#else
        (void)source;
        (void)arguments;
#endif
    }

    // WordWrap is part of the text chain. It is run against the private staged
    // value and the global buffer is restored before returning. On fallback,
    // the same wrap operation is replayed at its original place in the chain.
    void Wrap(int width, int indent) {
        StartAppend([width, indent] { WordWrap(width, indent); });
#ifdef PIRATES_MODERN
        if (CanStage()) {
            char previous[sizeof(g_strBuffer)];
            std::memcpy(previous, g_strBuffer, sizeof(previous));
            if (!CopyStagingToGlobal()) {
                m_failed = true;
            } else {
                const int lines = WordWrap(width, indent);
                std::size_t length = 0;
                while (length < sizeof(g_strBuffer) && g_strBuffer[length] != '\0') ++length;
                Utf8Text wrapped;
                if (lines < 0 || length == sizeof(g_strBuffer) ||
                    !Utf8Text::TryCreate(std::string_view(g_strBuffer, length), wrapped) ||
                    !CopyUtf8TextToBuffer(wrapped, m_staging, sizeof(m_staging))) {
                    m_failed = true;
                }
            }
            std::memcpy(g_strBuffer, previous, sizeof(previous));
        }
#endif
    }

    // Returns true only when the complete UTF-8 chain was published. A false
    // return means the complete legacy chain was replayed instead.
    bool Publish() {
        if (!m_initialized) return false;
#ifdef PIRATES_MODERN
        if (m_utf8Enabled && !m_failed && CopyStagingToGlobal()) {
            return true;
        }
#endif
        for (const std::function<void()>& operation : m_legacyOperations) {
            operation();
        }
        return false;
    }

private:
    void StartSet(std::function<void()> legacyCall) {
        m_legacyOperations.clear();
        m_legacyOperations.emplace_back(std::move(legacyCall));
        m_initialized = true;
        m_failed = false;
        m_staging[0] = '\0';
    }

    void StartAppend(std::function<void()> legacyCall) {
        if (!m_initialized) {
            m_initialized = true;
#ifdef PIRATES_MODERN
            if (m_utf8Enabled) {
                std::size_t length = 0;
                while (length < sizeof(g_strBuffer) && g_strBuffer[length] != '\0') ++length;
                Utf8Text prefix;
                if (length == sizeof(g_strBuffer) ||
                    !Utf8Text::TryCreate(std::string_view(g_strBuffer, length), prefix) ||
                    !CopyUtf8TextToBuffer(prefix, m_staging, sizeof(m_staging))) {
                    m_failed = true;
                }
            }
#endif
        }
        m_legacyOperations.emplace_back(std::move(legacyCall));
    }

#ifdef PIRATES_MODERN
    bool CanStage() const {
        return m_utf8Enabled && !m_failed && m_initialized;
    }

    bool CopyStagingToGlobal() const {
        std::size_t length = 0;
        while (length < sizeof(m_staging) && m_staging[length] != '\0') ++length;
        if (length == sizeof(m_staging)) return false;
        Utf8Text value;
        return Utf8Text::TryCreate(std::string_view(m_staging, length), value) &&
               CopyUtf8TextToBuffer(value, g_strBuffer, sizeof(g_strBuffer));
    }

    void Format(const char* source, std::initializer_list<Argument> arguments, bool append) {
        std::vector<Utf8FormatArgument> values;
        values.reserve(arguments.size());
        for (const Argument& argument : arguments) {
            if (!argument.value.has_value()) {
                m_failed = true;
                return;
            }
            values.push_back(*argument.value);
        }
        Utf8Text formatted;
        if (!g_textFormatter.FormatUtf8(source, values, &formatted)) {
            m_failed = true;
            return;
        }
        const bool copied = append
            ? AppendUtf8TextToBuffer(formatted, m_staging, sizeof(m_staging))
            : CopyUtf8TextToBuffer(formatted, m_staging, sizeof(m_staging));
        if (!copied) m_failed = true;
    }

    bool m_utf8Enabled = false;
#endif

    bool m_failed = false;
    bool m_initialized = false;
    char m_staging[sizeof(g_strBuffer)] = {};
    std::vector<std::function<void()>> m_legacyOperations;
};
