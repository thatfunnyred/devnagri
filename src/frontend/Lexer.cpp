#include "frontend/Lexer.hpp"
#include "utils/Logger.hpp"
#include "utils/ERRORS.hpp"

#include <iostream>
#include <vector>
#include <cctype>
#include <string_view>

// creates a vector of characters from a string of code ("hello" -> {"h", "e", "l", "l", "o"})
vector<char> Lexer::SplitString(const string& sourceCode)
{
    vector<char> src;

    // loop through all the chracters present in sourceCode
    for(int i = 0; i < sourceCode.length(); i++)
    {
        // push back the code to vector<char>
        src.push_back(sourceCode[i]);
    }

    return src;
}

// checks if the current character is an alphabet
bool Lexer::IsAlphabet(const char c) { return tolower(c) != toupper(c); }

// checks if the current character is an number
bool Lexer::IsNumber(const char c) { return '0' <= c && c <= '9'; }

// checks if the current character can be skipped
bool Lexer::IsSkippable(const char c) { return c == ' ' || c == '\n'; }

// tokenizes the source and return vector of tokens, to be parsed by the parser
vector<Lexer::TOKEN> Lexer::Tokenize(const string& sourceCode)
{
    vector<Lexer::TOKEN> tokens;
    int line = 1;

    // splits the string to a vector of characters
    vector<char> src = SplitString(sourceCode);
    
    // loop through the characters in the src
    for(int i = 0; i < src.size(); i++)
    {
        switch(src[i])
        {
            // ':' -> {foo: "bar"}, FOR(LET X : 10)
            case ':':
                tokens.push_back({ ":", Lexer::Colon });
                break;

            // ',' -> foo(bar, baz)
            case ',':
                tokens.push_back({ ",", Lexer::Comma });
                break;

            // '.' -> foo.bar, foo.bar()
            case '.':
                tokens.push_back({ ".", Lexer::Dot });
                break;

            // '"' -> "foo"
            case '"':
            {
                string str;

                int initLine = line;

                // advance to the next character after the opening '"'
                i++;

                // loop through the str until the character is closing '"'
                while(i < src.size() - 1 && src[i] != '"')
                {

                    // assign the value to the string and advance
                    str += src[i];
                    i++;
                }

                // check if eof is reached, if true then log error if the string literal was not closed
                if(i == src.size() - 1 && src[i] != '"')
                {

                    // log error and exit with code SUCCESS
                    string error = ERRORS::GenerateError(ERRORS::UNTERMINATED_STRING_LITERAL, {to_string(initLine)});
                    Logger::Log(Logger::ERROR, error);
                    exit(0);
                }

                // for loop automatically advances to the next character after the closing, '"'

                tokens.push_back({ str, Lexer::String });
                break;
            }

            // '!' -> !=
            case '!':
                tokens.push_back({ "!", Lexer::Exclamation });
                break;

            // '{' -> {foo: "bar"}, foo() {}, if() {}, for() {}, while() {}
            case '{':
                tokens.push_back({ "{", Lexer::OpenBrace });
                break;

            // '}' -> {foo: "bar"}, foo() {}, if() {}, for() {}, while() {}
            case '}':
                tokens.push_back({ "}", Lexer::CloseBrace });
                break;

            // '[' -> foo[bar]
            case '[':
                tokens.push_back({ "[", Lexer::OpenBracket });
                break;

            // ']' -> foo[bar]
            case ']':
                tokens.push_back({ "]", Lexer::CloseBracket });
                break;

            // '(' -> (foo + bar), foo(), if(), for(), while()
            case '(':
                tokens.push_back({ "(", Lexer::OpenParen });
                break;

            // ')' -> (foo + bar), foo(), if(), for(), while()
            case ')':
                tokens.push_back({ ")", Lexer::CloseParen });
                break;

            // '=' -> foo = bar, foo == bar, foo != bar, foo >= bar, foo <= bar
            case '=':
                tokens.push_back({ "=", Lexer::Equals });
                break;

            // '<' -> foo < bar, foo <= bar
            case '<':
                tokens.push_back({ "<", Lexer::LessThan });
                break;

            // '>' -> foo > bar, foo >= bar
            case '>':
                tokens.push_back({ ">", Lexer::GreaterThan });
                break;

            // ';' -> 
            case ';':
                tokens.push_back({ ";", Lexer::SemiColon });
                break;

            // 'oper' -> foo 'oper' bar
            case '+':
            case '-':
            case '*':
            case '/':
            {
                // creates a string of length one with the character to be assigned as the token value
                string oper(1, src[i]);

                tokens.push_back({ oper, Lexer::BinaryOperator });
                break;
            }

            // fall back for cases of identifiers, numbers and skippable characters
            default:

                // check if the current char is a number
                if(IsNumber(src[i])) {

                    // creates a string of length 1 with the current character
                    string num(1, src[i]);

                    // loop through the characters in src until
                    //  the value isnt a number and i isn't exceeding src's size
                    while(i + 1 < src.size() && IsNumber(src[i + 1]))
                    {

                        // push back the character and advance to the next character
                        num += src[i + 1];
                        i++;
                    }

                    // for loop automatically advances to the next character at i + 1
                    
                    tokens.push_back({num, Lexer::Number});

                // check if the current char is a identifier, (foo, foo1, foo_bar)
                }else if(IsAlphabet(src[i]) || src[i] == '_') {

                    // creates a string of length 1 with the current character
                    string word(1, src[i]);

                    // loop through the characters in src until
                    // the value isn't a string, a number, or '_', and i isn't exceeding src's size
                    while(i + 1 < src.size() && (IsAlphabet(src[i + 1]) || IsNumber(src[i + 1]) || src[i] == '_'))
                    {
                        // push back the character and advance to the next character
                        word += src[i + 1];
                        i++;
                    }

                    // for loop automatically advances to the next character at i + 1
                    
                    // check if the defined keyword already exists
                    if(Lexer::KEYWORDS.find(word) != Lexer::KEYWORDS.end())
                    {

                        // check the word for predefined keywords to write the value of either "+" or "-"
                        if(word == "ADD")
                        {
                            tokens.push_back({ "+", Lexer::BinaryOperator });
                        }else if(word == "SUBTRACT")
                        {
                            tokens.push_back({ "-", Lexer::BinaryOperator });
                        }else{
                            tokens.push_back({word, KEYWORDS[word]});
                        }
                    }else{
                        tokens.push_back({word, Lexer::Identifier});
                    }

                // check if the character is a line new character
                }else if(src[i] == '\n' || src[i] == '\r')
                {
                    line++;

                // check if the character can be skipped
                }else if(!IsSkippable(src[i])) {

                    // throw an error if an unrecognised character is found
                    string error = ERRORS::GenerateError(ERRORS::UNRECOGNISED_CHARACTER, {to_string(line)});
                    Logger::Log(Logger::ERROR, error);
                    exit(0);
                }
                break;
        }
    }

    // push the end of file token to mark the end of the entire file
    tokens.push_back({"EndOfFile", Lexer::Eof});

    return tokens;
}