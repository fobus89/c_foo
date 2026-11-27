#include <token.hpp>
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

struct Rune
{
    char32_t value;
    std::size_t width; // сколько байтов занял символ
};

using Result = std::expected<const TokenType, const LexerError>;
using RuneResult = std::expected<Rune, LexerError>;

class Lexer
{
private:
    std::string data{};
    size_t pos{};

public:
    Result nextToken();
    Result readNumber();
    Result freeLexer();
    Result readIdent();
    Result readStr();
    Result readKeyword();
    RuneResult peekRune() const;
};
