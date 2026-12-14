#pragma once
#include <vector>
#include <unordered_map>

class Lexer
{
    public:
        enum TOKEN_TYPE {
            Number,
            Identifier,
            Equals,
            OpenParen,
            CloseParen,
            BinaryOperator,
            Let,
            Null,
            Eof
        };

        struct TOKEN {
            std::string value;
            TOKEN_TYPE tokenType;
        };

        std::vector<TOKEN> Tokenize(const std::string& sourceCode);

    private:
        std::unordered_map<std::string, TOKEN_TYPE> KEYWORDS = {
            {"LET", Let},
        };
        
        std::vector<char> SplitString(const std::string& sourceCode);
        bool IsAlphabet(const char c);
        bool IsNumber(const char c);
        bool IsSkippable(const char c);
};