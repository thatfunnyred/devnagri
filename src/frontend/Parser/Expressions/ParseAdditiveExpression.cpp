#include "frontend/Parser.hpp"

// definition for ParseAdditiveExpression, returns AST::Expression,
// checks if the current expression is of type addition or subtraction 
// returns a BinaryExpression node if true
unique_ptr<AST::Expression> Parser::ParseAdditiveExpression()
{

    // pass the left side of the expression to ParseMultiplicativeExpression -> *foo* + bar
    unique_ptr<AST::Expression> left = ParseMultiplicativeExpression();

    // loop until the current token isn't either '+' or '-'
    while(at().value == "+" || at().value == "-")
    {
        
        // eat the current token and assigns its value to the operator
        const string oper = eat().value;

        // parse the right side of the expression -> foo + *bar*
        unique_ptr<AST::Expression> right = ParseMultiplicativeExpression();

        // create a BinaryExpression node to be defined as newLeft 
        auto newLeft = make_unique<AST::BinaryExpression>();

        // populate the values of the binary expression
        newLeft->left = move(left);
        newLeft->right = move(right);
        newLeft->oper = oper;

        // shift the newLeft to the actual left
        left = move(newLeft);
    }

    return left;
}
