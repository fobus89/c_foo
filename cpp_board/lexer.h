#include <token.h>
#include <expected>
// #include <string>

enum class LexerError;

using Result = std::expected<const TokenType, const LexerError>;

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
    void readUTF8();
};
