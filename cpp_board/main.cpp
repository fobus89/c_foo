#include <array>
#include <utility>
#include <functional>
#include <ostream>
#include <variant>
#include <cstdint>
#include <print>
#include <string>
#include <concepts>
#include <type_traits>

// #include "main.h"

// constexpr std::size_t Parser::index(tokenType t)
// {
//     return static_cast<std::size_t>(t);
// }

// void Parser::nudRegister(tokenType t, NudHandler h)
// {
//     nud[index(t)] = h;
// }

// void Parser::stmtRegister(tokenType t, StmtHandler handler)
// {
//     bp[index(t)] = BindingPower::LOWEST;
//     stmt[index(t)] = handler;
// }

// void Parser::ledRegister(tokenType t, BindingPower _bp, LedHandler handler)
// {
//     bp[index(t)] = _bp;
//     led[index(t)] = handler;
// }

// Parser::StmtHandler Parser::getStmt(tokenType t)
// {
//     return stmt[index(t)];
// }

// Parser::NudHandler Parser::getNud(tokenType t)
// {
//     return nud[index(t)];
// }

// Parser::LedHandler Parser::getLed(tokenType t)
// {
//     return led[index(t)];
// }

// BindingPower Parser::getBp(tokenType t)
// {
//     return bp[index(t)];
// }

// Expr Parser::parseStmt()
// {
//     if (const auto &handler = stmt[index(current())])
//     {
//         return handler(*this);
//     }

//     return parseExpr(BindingPower::LOWEST);
// }

// Expr Parser::parseExpr(BindingPower _bp)
// {

//     auto nud_handler = nud[index(current())];
//     if (nud_handler == nullptr)
//     {
//         return Expr{};
//     }

//     Expr left = nud_handler(*this);
//     if (false)
//     {
//         return left;
//     }

//     while (1)
//     {

//         tokenType curr_tok = current();

//         BindingPower cur_bp = bp[index(curr_tok)];
//         if (cur_bp <= _bp)
//         {
//             break;
//         }

//         LedHandler handler = led[index(curr_tok)];
//         if (handler == nullptr)
//         {
//             return Expr{};
//         }

//         left = handler(*this, left, cur_bp);
//         if (false)
//         {
//             return left;
//         }
//     }

//     return left;

// }

namespace value
{
    template <typename... Args>
    using Type = std::variant<Args...>;
}

struct Node
{
private:
    const void *data;
    value::Type<double, int, float> (*evalFn)(const void *);

public:
    template <typename T>
        requires(!std::same_as<std::remove_cv_t<T>, Node>)
    Node(T &obj) : data(&obj), evalFn([](const void *ptr)
                                      { return static_cast<const T *>(ptr)->eval(); })
    {
    }

    inline value::Type<double, int, float> eval() const
    {
        return evalFn(data);
    }
};

struct Intenger
{
    double value;

    inline constexpr value::Type<double, int, float> eval() const
    {
        return value;
    }
};

template <typename Left, typename Right>
struct BinaryOp
{
    Left left;
    Right right;

    constexpr value::Type<double, int, float> eval() const
    {
        const double a = std::get<double>(left.eval());
        const double b = std::get<double>(right.eval());
        return a + b;
    }
};
#include <print>

class Main2
{
private:
    int data{};

public:
    Main2(int &v) : data(v)
    {
        std::println("copy");
    }
    Main2(int &&v) : data(std::move(v))
    {
        std::println("move");
    }
};

template <typename T>
void foo(T &&v)
{
    Main2{std::forward<T>(v)};
}

int main()
{

    int a = 12;

    foo(25);

    foo(std::move(a));

    return 0;

    Intenger x{10};
    Intenger y{12};
    BinaryOp sum{Node{x}, Node{y}};
    Node root{sum};
    BinaryOp sum2{root, root};

    std::println("{}", std::get<double>(sum2.eval()));

    return 0;
}
