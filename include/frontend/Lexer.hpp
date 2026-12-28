#pragma once
#include <vector>
#include <unordered_map>

using namespace std;

class Lexer
{
    public:

        // Enum definition for all types of tokens supported in the language
        enum TOKEN_TYPE {
            // Values
            Number,
            String,

            // var
            Identifier,

            // operands
            Equals,
            OpenParen,
            CloseParen,
            SemiColon,
            Colon,
            Comma,
            OpenBrace,
            CloseBrace,
            OpenBracket,
            CloseBracket,
            BinaryOperator,
            Dot,
            Exclamation,
            GreaterThan,
            LessThan,

            // definition for var
            Let,
            Const,
            Fn,
            If,
            Else,
            For,
            While,

            // End of file type
            Eof
        };

        // Token struct
        struct TOKEN {
            string value;
            TOKEN_TYPE tokenType;
        };

        // tokenize function written at .cpp file
        std::vector<TOKEN> Tokenize(const string& sourceCode);

    private:

        // Store and allocate known keywords
        std::unordered_map<string, TOKEN_TYPE> KEYWORDS = {
            {"LET", Let},
            {"CONST", Const},
            {"ADD", BinaryOperator},
            {"SUBTRACT", BinaryOperator},
            {"FN", Fn},
            {"IF", If},
            {"ELSE", Else},
            {"FOR", For},
            {"WHILE", While}
        };
        
        // utility function for basic operations
        std::vector<char> SplitString(const string& sourceCode);
        bool IsAlphabet(const char c);
        bool IsNumber(const char c);
        bool IsSkippable(const char c);
};