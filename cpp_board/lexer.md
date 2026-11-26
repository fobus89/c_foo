```c++
#include <algorithm>
#include <cstdint>
#include <unicode/utf8.h>

// Внутри метода Lexer
if (pos >= data.size()) {
    return TokenType::TOKEN_EOF;
}

const auto* bytes = reinterpret_cast<const std::uint8_t*>(data.data() + pos);
const auto available = static_cast<std::int32_t>(
    std::min<std::size_t>(4, data.size() - pos)
);

std::int32_t width = 0;
UChar32 ch;
U8_NEXT(bytes, width, available, ch);

if (ch < 0) {
    return std::unexpected(LexerError::LEX_INVALID_INPUT);
}

// ch — кодовая точка, width — её длина в байтах.
// Когда лексер принял символ:
pos += width;
```
