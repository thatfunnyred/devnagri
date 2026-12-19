#pragma once
#include <vector>
#include <unordered_map>

class Lexer
{
    public:

        // Enum definition for all types of tokens supported in the language
        enum TOKEN_TYPE {
            // Values
            Number,

            // var
            Identifier,

            // opperands
            Equals,
            OpenParen,
            CloseParen,
            SemiColon,
            Colon,
            Comma,
            OpenBrace,
            CloseBrace,
            BinaryOperator,

            // definition for var
            Let,
            Const,

            // End of file type
            Eof
        };

        // Token struct
        struct TOKEN {
            std::string value;
            TOKEN_TYPE tokenType;
        };

        // tokenize function written at .cpp file
        std::vector<TOKEN> Tokenize(const std::string& sourceCode);

    private:

        // Store and allocate known keywords
        std::unordered_map<std::string, TOKEN_TYPE> KEYWORDS = {
            {"LET", Let},
            {"CONST", Const},
            {"ADD", BinaryOperator},
            {"SUBTRACT", BinaryOperator}
        };
        
        // utility function for basic operations
        std::vector<char> SplitString(const std::string& sourceCode);
        bool IsAlphabet(const char c);
        bool IsNumber(const char c);
        bool IsSkippable(const char c);
};