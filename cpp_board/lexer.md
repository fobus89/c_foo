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

```c++
#include <cstdint>
#include <fstream>
#include <generator>
#include <print>
#include <stdexcept>
#include <unicode/utf8.h>

std::generator<char32_t> readUtf8(std::istream& in)
{
    char bytes[4];

    while (in.get(bytes[0])) {
        const auto first = static_cast<std::uint8_t>(bytes[0]);

        if (U8_IS_SINGLE(first)) {
            co_yield static_cast<char32_t>(first);
            continue;
        }

        if (!U8_IS_LEAD(first))
            throw std::runtime_error("Invalid UTF-8");

        const int extra = U8_COUNT_TRAIL_BYTES(first);
        if (!in.read(bytes + 1, extra)) {
            if (in.bad())
                throw std::runtime_error("Read error");
            throw std::runtime_error("Truncated UTF-8");
        }

        int offset = 0;
        UChar32 ch;
        U8_NEXT(bytes, offset, 1 + extra, ch);

        if (ch < 0)
            throw std::runtime_error("Invalid UTF-8");

        co_yield static_cast<char32_t>(ch);
    }

    if (!in.eof() || in.bad())
        throw std::runtime_error("Read error");
}
```

```c++
auto chars = readUtf8(file);
auto it = chars.begin();

if (it != chars.end()) {
    char32_t ch = *it;  // посмотреть текущий символ
    ++it;               // прочитать следующий
}
```
