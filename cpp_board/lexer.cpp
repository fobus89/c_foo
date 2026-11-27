#include <token.h>
#include <lexer.hpp>
#include <expected>
#include <unicode/utf8.h>

constexpr bool isAsciiAlpha(uint8_t c)
{
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z');
}

constexpr bool isAsciiDigit(uint8_t c)
{
    return c >= '0' && c <= '9';
}

constexpr bool isAsciiIdentifier(uint8_t c)
{
    return isAsciiAlpha(c) ||
           isAsciiDigit(c) ||
           c == '_';
}

Result Lexer::nextToken()
{
    while (pos < data.size() &&
           std::isspace(static_cast<unsigned char>(data[pos])))
    {
        ++pos;
    }

    if (pos >= data.size())
    {
        return TokenType::TOKEN_EOF;
    }

    auto rune = peekRune();
    if (!rune)
        return std::unexpected(rune.error());

    pos += rune->width;

    if (rune->value >= U'0' && rune->value <= U'9')
    {
        return readNumber();
    }

    if (rune->value == U'"')
    {
        return readStr();
    }

    return readIdent();
}

Result Lexer::readNumber()
{
}

Result Lexer::freeLexer()
{
}

Result Lexer::readIdent()
{
}

Result Lexer::readStr()
{
}

Result Lexer::readKeyword()
{
}

RuneResult Lexer::peekRune() const
{
    if (pos >= data.size())
        return std::unexpected(LexerError::LEX_EOF);

    if (data.size() > std::numeric_limits<std::int32_t>::max())
        return std::unexpected(LexerError::LEX_INVALID_INPUT);

    const auto *bytes = reinterpret_cast<const std::uint8_t *>(data.data());
    const auto length = static_cast<std::int32_t>(data.size());
    const auto start = static_cast<std::int32_t>(pos);
    auto next = start;

    UChar32 ch;
    U8_NEXT(bytes, next, length, ch);

    if (ch < 0)
        return std::unexpected(LexerError::LEX_INVALID_INPUT);

    return Rune{
        static_cast<char32_t>(ch),
        static_cast<std::size_t>(next - start)};
}

struct Token
{
    TokenKind kind;
    uint32_t offset;
    uint32_t length;
};

Token Lexer::nextToken()
{
    if (pos >= source.size())
        return makeEOF();

    uint8_t c = source[pos];

    if (c >= 0x80)
        return lexUnicode();

    if (isAsciiAlpha(c) || c == '_')
        return lexIdentifier();

    if (isAsciiDigit(c))
        return lexNumber();

    switch (c)
    {
    case '"':
        return lexString();
    case '+':
        return lexPlus();
    case '-':
        return lexMinus();
    case '/':
        return lexSlash();

        // ...
    }

    return lexUnknown();
}

Token Lexer::lexUnicode()
{
    auto [cp, length] = decodeUtf8(source, pos);

    if (length == 0)
    {
        ++pos;
        return makeError("Invalid UTF-8");
    }

    if (isXidStart(cp))
        return lexIdentifier();

    pos += length;
    return makeError("Unexpected Unicode character");
}

Token Lexer::lexIdentifier()
{
    size_t start = pos;

    while (pos < source.size())
    {
        auto c = static_cast<uint8_t>(source[pos]);

        // ASCII Fast Path
        if (c < 0x80)
        {
            if (!isAsciiIdentifier(c))
                break;

            ++pos;
        }
        // Unicode Slow Path
        else
        {
            auto [cp, length] = decodeUtf8(source, pos);

            if (length == 0 || !isXidContinue(cp))
                break;

            pos += length;
        }
    }

    return Token{
        TokenKind::Identifier,
        start,
        pos - start};
}