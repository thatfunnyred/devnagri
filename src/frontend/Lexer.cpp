#include <iostream>
#include "frontend/Lexer.hpp"
#include <vector>
#include <cctype>
#include <string_view>

vector<char> Lexer::SplitString(const string& sourceCode)
{
    vector<char> src;

    for(int i = 0; i < sourceCode.length(); i++)
    {
        src.push_back(sourceCode[i]);
    }

    return src;
}

bool Lexer::IsAlphabet(const char c) { return tolower(c) != toupper(c); }

bool Lexer::IsNumber(const char c) { return '0' <= c && c <= '9'; }

bool Lexer::IsSkippable(const char c) { return c == ' ' || c == '\n'; }

vector<Lexer::TOKEN> Lexer::Tokenize(const string& sourceCode)
{
    vector<Lexer::TOKEN> tokens;
    vector<char> src = SplitString(sourceCode);
    
    for(int i = 0; i < src.size(); i++)
    {
        switch(src[i])
        {
            case ':':
                tokens.push_back({ ":", Lexer::Colon });
                break;
            case ',':
                tokens.push_back({ ",", Lexer::Comma });
                break;
            case '.':
                tokens.push_back({ ".", Lexer::Dot });
                break;
            case '"':
            {
                string value;
                while(i + 1 < src.size() && src[i + 1] != '"')
                {
                    value += src[i + 1];
                    i++;
                }

                if(i + 1 == src.size() && src[i] != '"')
                {
                    cerr << "expect string to be closed with quotes, none mentioned. The string was never closed." << endl;
                    exit(0);
                }

                i++;

                tokens.push_back({ value, Lexer::String });
                break;
            }
            case '!':
                tokens.push_back({ "!", Lexer::Exclamation });
                break;
            case '{':
                tokens.push_back({ "{", Lexer::OpenBrace });
                break;
            case '}':
                tokens.push_back({ "}", Lexer::CloseBrace });
                break;
            case '[':
                tokens.push_back({ "[", Lexer::OpenBracket });
                break;
            case ']':
                tokens.push_back({ "]", Lexer::CloseBracket });
                break;
            case '(':
                tokens.push_back({ "(", Lexer::OpenParen });
                break;
            case ')':
                tokens.push_back({ ")", Lexer::CloseParen });
                break;
            case '=':
                tokens.push_back({ "=", Lexer::Equals });
                break;
            case '<':
                tokens.push_back({ "<", Lexer::LessThan });
                break;
            case '>':
                tokens.push_back({ ">", Lexer::GreaterThan });
                break;
            case ';':
                tokens.push_back({ ";", Lexer::SemiColon });
                break;
            case '+':
            case '-':
            case '*':
            case '/':
            {
                string str(1, src[i]);

                tokens.push_back({ str, Lexer::BinaryOperator });
                break;
            }
            default:
                if(IsNumber(src[i])) {

                    string number;
                    number = src[i];
                    while(i + 1 < src.size() && IsNumber(src[i + 1]))
                    {
                        number += src[i + 1];
                        i++;
                    }
                    
                    tokens.push_back({number, Lexer::Number});
                }else if(IsAlphabet(src[i])) {
                    
                    string word;    
                    word = src[i];
                    while(i + 1 < src.size() && (IsAlphabet(src[i + 1]) || IsNumber(src[i + 1])))
                    {
                        word += src[i + 1];
                        i++;
                    }

                    if(Lexer::KEYWORDS.find(word) != Lexer::KEYWORDS.end())
                    {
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
                }else if(!IsSkippable(src[i])) {
                    cerr << "unrecognised characted found in source at " + to_string(i) << endl;
                    exit(0);
                }
                break;
        }
    }

    tokens.push_back({"EndOfFile", Lexer::Eof});

    return tokens;
}