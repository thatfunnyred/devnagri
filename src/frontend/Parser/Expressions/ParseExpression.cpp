#include "frontend/Parser.hpp"

// definition for ParseExpression, returns AST::Expression, passes the call to ParseAssignmentExpression() 
unique_ptr<AST::Expression> Parser::ParseExpression()
{
    return ParseAssignmentExpression();
}
