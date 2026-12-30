#include "frontend/Parser.hpp"

// definition for ParseCallExpression, returns AST::Expression,
// create and return a CallExpression node
unique_ptr<AST::Expression> Parser::ParseCallExpression(unique_ptr<AST::Expression> member)
{

    // create a CallExpression AST node
    auto callExpr = make_unique<AST::CallExpression>();
    
    // assign the MemberExpression as the caller
    callExpr->caller = move(member);
    
    // ParseArgs of the function call and move them into args of CallExpression node -> (...args)
    callExpr->args = move(ParseArgs());
    
    // check if the current token is of type '(' -> foo()()
    if(at().tokenType == Lexer::OpenParen)
    {

        // recursive call to ParseCallExpression to parse the call again 
        return ParseCallExpression(move(callExpr));
    }
    
    return callExpr;
}