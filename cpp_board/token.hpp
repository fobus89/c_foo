#include <cstddef>
#include <cstdint>
#include <variant>
#include <string>
#include <vector>

struct Token;

using Data = std::variant<
    std::monostate,
    std::nullptr_t,
    bool,
    std::int8_t, std::uint8_t,
    std::int16_t, std::uint16_t,
    std::int32_t, std::uint32_t,
    std::int64_t, std::uint64_t,
    float,
    double,
    std::string_view,
    std::string,
    std::vector<Token>>;

enum class TokenType
{
    TOKEN_EOF = 0,
    TOKEN_ILEGALL,
    TOKEN_NUMBER,
    TOKEN_IDENT,
    TOKEN_STRING,
    TOKEN_STRING_FORMAT,
    TOKEN_IF,
    TOKEN_ELSE,
    TOKEN_WHILE,
    TOKEN_RETURN,
    TOKEN_FOR,
    TOKEN_BANG,
    TOKEN_PLUS_PLUS,
    TOKEN_MINUS_MINUS,
    TOKEN_MULT_MULT,
    TOKEN_DIV_DIV,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_MULT,
    TOKEN_DIV,
    TOKEN_EQ,
    TOKEN_EQ_EQ,
    TOKEN_LBRACE,
    TOKEN_RBRACE,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_COUNT,
};

struct Token
{
    TokenType type{};
    Data data{};
    std::string_view lexeme{};
};
