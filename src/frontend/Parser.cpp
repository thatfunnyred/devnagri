#include <memory>

#include "frontend/Parser.hpp"
#include "frontend/AST.hpp"
#include "frontend/Lexer.hpp"

// returns the current token as is
Lexer::TOKEN Parser::at()
{
    return tokens[0];
}

// returns the next token after the current one if it exists,
// otherwise returns the current token
Lexer::TOKEN Parser::next()
{
    // return if the next token or current token if 
    // next token doesn't exist  
    return tokens.size() > 1 ? tokens[1] : tokens[0];
}

// returns the current token and removes 
// it, and then pops the element from the vector<Lexer::TOKEN>
Lexer::TOKEN Parser::eat()
{

    // save the current token, and then pop it from the array
    Lexer::TOKEN tk = tokens[0];
    tokens.erase(tokens.begin());

    // returns the current token
    return tk;
}

// expects a certain type of token, returns and pops the token, if
// found, or else throws an error with exit code SUCCESS
Lexer::TOKEN Parser::expect(Lexer::TOKEN_TYPE type, string error)
{
    Lexer::TOKEN tk = tokens[0];

    // checks if the current token does not match the given Token Type
    if(tk.tokenType != type)
    {
        // log error and exit with exit code SUCCESS
        cerr << error << endl;
        exit(0);
    }

    // eat and return the token
    return eat();
}

// checks if the current token is that of type EndOfFile
bool Parser::NotEof()
{

    // return if the current token is of type EndOfFile
    return tokens[0].tokenType != Lexer::Eof;
}