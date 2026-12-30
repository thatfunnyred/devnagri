#include "frontend/Parser.hpp"

// definition for ParseMultiplicativeExpression, returns AST::Expression,
// checks if the current expression is of type multiplication or division 
// returns a BinaryExpression node if true
unique_ptr<AST::Expression> Parser::ParseMultiplicativeExpression()
{
    // pass the left side of the expression to ParseMultiplicativeExpression -> *foo* / bar
    unique_ptr<AST::Expression> left = ParseCallMemberExpression();

    // loop until the current token isn't '*', '/' or '%'
    while(at().value == "*" || at().value == "/" || at().value == "%")
    {
        
        // eat the current token and assigns its value to the operator
        const string oper = eat().value;

        // parse the right side of the expression -> foo / *bar*
        unique_ptr<AST::Expression> right = ParseCallMemberExpression();

        // populate the values of the binary expression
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