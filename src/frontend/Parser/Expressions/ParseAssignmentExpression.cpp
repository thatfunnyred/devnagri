#include "frontend/Parser.hpp"

// definition for ParseAssignmentExpression, returns AST::Expression, 
// forwards the left to ParseObjectExpression(), and check if an equals sign exists 
// passing to a higher precidence, method 
// create assignment expression if it does and return it
unique_ptr<AST::Expression> Parser::ParseAssignmentExpression()
{
    unique_ptr<AST::Expression> left = ParseObjectExpression();

    // check if the current token is Equals (=)
    if(at().tokenType == Lexer::Equals)
    {

        // eat and advance to the next token, parse and assign the value
        eat();
        unique_ptr<AST::Expression> value = ParseAssignmentExpression();

        // create an AssignmentExpression node, and populate the values
        auto assignmentExpr = make_unique<AST::AssignmentExpression>();
        assignmentExpr->assigne = move(left);
        assignmentExpr->value = move(value);

        // return the created node
        return assignmentExpr;
    }

    return left;
}
