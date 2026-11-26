#include <token.h>
#include <lexer.h>
#include <expected>
// #include <string>

enum class LexerError
{
    LEX_OK = 0,
    LEX_EOF,
    LEX_INVALID_INPUT,   // lexer или token == NULL
    LEX_OUT_OF_MEMORY,   // если выделяешь память
    LEX_UNEXPECTED_CHAR, // недопустимый символ
};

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

    const auto ch = static_cast<unsigned char>(data[pos]);

    if (std::isdigit(ch))
    {
        return readNumber();
    }

    if (ch == '"')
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
