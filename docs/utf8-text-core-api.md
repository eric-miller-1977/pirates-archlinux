# UTF-8 text core API

Utf8Text is an owning value for validated, user-visible UTF-8 text. It is
intentionally separate from the byte-oriented game String, legacy CP1251
bytes, resource identifiers, filesystem paths and UTF-16 values.

## Contract

- TryCreate accepts only well-formed UTF-8 and leaves its output unchanged
  on failure.
- Embedded U+0000 and an initial U+FEFF byte-order mark are rejected.
  An interior U+FEFF is retained as an ordinary scalar value.
- The exact input bytes are retained. No Unicode normalization or case folding
  is performed.
- All indexed operations use Unicode code points (Unicode scalar values), not
  UTF-8 byte positions. ByteOffsetForCodePoint is the explicit conversion
  between the two coordinate systems.
- Iteration yields char32_t code points. It does not segment grapheme
  clusters: combining marks, emoji modifiers and ZWJ sequences may consist of
  multiple iteration elements.
- The type has no implicit conversion to the legacy String, std::string,
  a filesystem path or UTF-16. Bytes() is the explicit read-only UTF-8 byte
  view.

## Example

    Utf8Text name;
    if (!Utf8Text::TryCreate("Капитан Ёж", name)) {
        // Reject malformed or forbidden user text.
    }

    for (char32_t codePoint : name) {
        // Process one Unicode scalar value.
    }

    std::size_t byteOffset = 0;
    if (name.ByteOffsetForCodePoint(8, byteOffset)) {
        // byteOffset is measured in UTF-8 bytes, not code points.
    }

    name.AppendCodePoint(0x1F600);
    name.PopBackCodePoint();
    name.TruncateCodePoints(5);

This API is a storage and text-coordinate primitive only. It does not alter
legacy string semantics, rendering, input handling, save formats or resource
lookup.
