#include <array>
#include <utility>
#include <functional>
#include <memory>
#include <string>
#include <variant>
#include <cstdint>

enum class tokenType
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

enum class BindingPower
{
    BP_NONE = 0,
    LOWEST,
    COMMA,
    ASSIGMENT,
    LOGICAL,
    RELATIONAL,
    ADDITIVE,
    MUPTIPLICATIVE,
    UNARY,
    CALL,
    MEMBER,
    PRIMARY,
    HIGHEST,
};

namespace value
{
    using Type = std::variant<std::int64_t, double, std::string>;
}

class Expr
{
public:
    virtual ~Expr() = default;

    // virtual std::pair<value::Type, Error> Eval(Ctx ctx) = 0;
    // virtual std::string Type(Ctx ctx) = 0;
};

class Parser
{

public:
    Expr parseStmt();
    Expr parseExpr(BindingPower _bp);

private:
    template <typename T>
    using Thandler = std::array<T, static_cast<std::size_t>(tokenType::TOKEN_COUNT)>;
    using NudHandler = std::function<Expr(Parser &)>;
    using StmtHandler = std::function<Expr(Parser &)>;
    using LedHandler = std::function<Expr(Parser &, Expr, BindingPower)>;

    Thandler<NudHandler> nud{};
    Thandler<StmtHandler> stmt{};
    Thandler<LedHandler> led{};
    Thandler<BindingPower> bp{};

    StmtHandler getStmt(tokenType);
    NudHandler getNud(tokenType);
    LedHandler getLed(tokenType);
    BindingPower getBp(tokenType);

    void nudRegister(tokenType, NudHandler h);
    void stmtRegister(tokenType, StmtHandler handler);
    void ledRegister(tokenType, BindingPower _bp, LedHandler handler);

    static constexpr std::size_t index(tokenType t)
    {
        return static_cast<std::size_t>(t);
    }

    constexpr tokenType current();
};
