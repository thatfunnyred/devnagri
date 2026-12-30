#include "frontend/Parser.hpp"

// definition for ParseMemberExpression, returns AST::Expression,
// checks if the current expression is of type member expression -> foo()
// passes it to ParseCallExpression node if true
unique_ptr<AST::Expression> Parser::ParseCallMemberExpression()
{

    // pass the current token to be parsed by ParseMemberExpresson
    unique_ptr<AST::Expression> member = ParseMemberExpression();
    
    // checks if the current token is of type '(' -> foo**(**)
    if(at().tokenType == Lexer::OpenParen)
    {

        // returns the ParseCallExpression if parenthesis exist
        return ParseCallExpression(move(member));
    }

    return member;
}
