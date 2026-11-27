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

enum class Kind
{
    none,
    plus,
    increment,
    dot,
    ellipsis,
    greater,
    shift,
    shiftAssign,
    unsignedShift,
    unsignedShiftAssign
};

struct Rule
{
    std::string_view text;
    Kind type;
};

constexpr Rule rules[] = {
    {"+", Kind::plus},
    {"++", Kind::increment},
    {".", Kind::dot},
    {"...", Kind::ellipsis},
    {">", Kind::greater},
    {">>", Kind::shift},
    {">>=", Kind::shiftAssign},
    {">>>", Kind::unsignedShift},
    {">>>=", Kind::unsignedShiftAssign},
};

// using u32string = std::basic_string<char32_t>;

// #include <string_view>

// #include <simdutf.h>

// std::string toUtf8(std::u32string_view source)
// {
//     std::string result(source.size() * 4, '\0');

//     size_t size = simdutf::convert_utf32_to_utf8(
//         source.data(),
//         source.size(),
//         result.data());

//     result.resize(size);
//     return result;
// }

struct String : std::string
{
    using std::string::string;

    String repeat(std::size_t n) const
    {
        String result;
        for (std::size_t i = 0; i < n; ++i)
            result += *this;
        return result;
    }

    auto some()
    {
        auto xx = this->size();

        return xx;
    }

    String operator*(std::size_t count)
    {
        return repeat(count);
    }

    //     std::string operator*(std::size_t count)
    //     {
    //         return repeat(count);
    //     }
};

template <>
struct std::formatter<String, char>
    : std::formatter<std::string_view, char>
{
};

using Number = value::Type<double, int, float>;

template <class T, class Variant>
inline constexpr bool contains_type = false;

template <class T, class... Types>
inline constexpr bool contains_type<T, std::variant<Types...>> =
    (std::same_as<T, Types> || ...);

template <class T>
    requires contains_type<T, Number>
constexpr Number makeNumber(T value)
{
    return value;
}

constexpr Number operator+(const Number &a, const Number &b)
{
    return std::visit([](auto x, auto y) -> Number
                      { return x + y; }, a, b);
}

struct Number2
{
    using Data = std::variant<double, int, float>;
    Data data;

    constexpr Number2(double x) : data(x) {}
    constexpr Number2(int x) : data(x) {}
    constexpr Number2(float x) : data(x) {}

    constexpr operator double() const
    {
        return std::visit([](auto x)
                          { return static_cast<double>(x); }, data);
    }

    friend constexpr Number2 operator+(const Number2 &a, const Number2 &b)
    {
        return std::visit([](auto x, auto y) -> Number2
                          { return x + y; }, a.data, b.data);
    }
};

// constexpr double operator+(const Number &a, const Number &b)
// {
//     return std::visit([](auto x, auto y)
//                       { return static_cast<double>(x) + static_cast<double>(y); }, a, b);
// }

int main()
{

    Number2 a = 42;
    Number2 b = 0.5;
    Number2 c = 1;

    auto x = a + b + c; // тип x — Number2, внутри data — double 43.5
    static_assert(std::same_as<decltype(x), Number2>);
    return 0;
    // auto a = makeNumber(42);   // int    — OK
    // auto b = makeNumber(3.14); // double — OK
    // auto c = makeNumber(1.5f); // float  — OK

    // std::println("{}", std::get<double>(a + b + c));

    // std::println("{}" a + b + c);

    // return 0;
    // String word = "ha";
    // String result = word * 30;

    // String word2 = result;

    // std::println("{}", result);

    // // std::u32string_view source = U"let число = 42;";

    // // std::println("{}", toUtf8(source));
    // return 0;

    // Intenger x{10};
    // Intenger y{12};
    // BinaryOp sum{Node{x}, Node{y}};
    // Node root{sum};
    // BinaryOp sum2{root, root};

    // std::println("{}", std::get<double>(sum2.eval()));

    // return 0;
}
