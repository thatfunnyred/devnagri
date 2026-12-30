#pragma once
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

class Lexer
{
    public:

        // Enum definition for all types of tokens supported in the language
        enum TOKEN_TYPE {
            // VALUES
            Number,
            String,

            // VAR
            Identifier,

            // OPERANDS
            Equals,
            OpenParen,
            CloseParen,
            SemiColon,
            OpenBrace,
            CloseBrace,
            OpenBracket,
            CloseBracket,
            BinaryOperator,
            Exclamation,
            GreaterThan,
            LessThan,
            Comma,
            Colon,
            Dot,

            // KEYWORDS
            Let,
            Const,
            Fn,
            If,
            Else,
            For,
            While,

            // ENDOFFILE
            Eof
        };

        // Token struct
        struct TOKEN {
            string value;
            TOKEN_TYPE tokenType;
        };

        // toknize the string or code
        std::vector<TOKEN> Tokenize(const string& sourceCode);

    private:

        // Store and allocate known keywords
        std::unordered_map<string, TOKEN_TYPE> KEYWORDS = {
            // ASSIGNMENTS
            {"LET", Let},
            {"CONST", Const},

            // OPERATORS
            {"ADD", BinaryOperator},
            {"SUBTRACT", BinaryOperator},

            // SYNTAX
            {"FN", Fn}, // Function
            {"IF", If}, // If
            {"ELSE", Else}, // Else
            {"FOR", For}, // For
            {"WHILE", While} // While
        };
        
        // utility function for basic operations
        std::vector<char> SplitString(const string& sourceCode);
        bool IsAlphabet(const char c);
        bool IsNumber(const char c);
        bool IsSkippable(const char c);
};