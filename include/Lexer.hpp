#pragma once
#include <vector>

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
            Let
        };

        struct TOKEN {
            std::string value;
            TOKEN_TYPE tokenType;
        };

        std::vector<char> SplitString(const std::string& sourceCode);
        bool IsAlphabet(const char c);
        bool IsNumber(const char c);
        std::vector<TOKEN> Tokenize(const std::string& sourceCode);
};