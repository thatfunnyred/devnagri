#include <iostream>
#include "Lexer.hpp"
#include <vector>
#include <cctype>
#include <string_view>

using namespace std;

vector<char> Lexer::SplitString(const std::string& sourceCode)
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

vector<Lexer::TOKEN> Lexer::Tokenize(const string& sourceCode)
{
    vector<Lexer::TOKEN> tokens;
    vector<char> src = SplitString(sourceCode);
    
    for(int i = 0; i < src.size(); i++)
    {
        
        switch(src[i])
        {
            case '(':
                tokens.push_back({ "(", Lexer::OpenParen });
                break;
            case ')':
                tokens.push_back({ ")", Lexer::CloseParen });
                break;
            case '=':
                tokens.push_back({ "=", Lexer::Equals });
                break;
            case '+':
            case '-':
            case '*':
            case '/':
            {
                std::string str(1, src[i]);

                tokens.push_back({ str, Lexer::BinaryOperator });
                break;
            }
            default:
                if(IsNumber(src[i])) {
                    string number;
                    while(i < src.size() && IsNumber(src[i]))
                    {
                        number += src[i];
                        i++;
                    }
                    
                    tokens.push_back({number, Lexer::Number});
                }else if(IsAlphabet(src[i])) {
                    string word;
                    while(i < src.size() && IsAlphabet(src[i]))
                    {
                        word += src[i];
                        i++;
                    }

                    tokens.push_back({word, Lexer::Identifier});
                }
                break;
        }
    }

    return tokens;
}