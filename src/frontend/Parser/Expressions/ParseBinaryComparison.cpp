#include "frontend/Parser.hpp"

// definition for ParseBinaryComparison, returns AST::Expression,
// checks if the current tokens are of format -> foo == bar 
// returns a BinaryComparison node if they do
unique_ptr<AST::Expression> Parser::ParseBinaryComparison()
{
    
    // passes the current token forward to parse the left side of the expression -> *foo* == bar
    unique_ptr<AST::Expression> left = ParseAdditiveExpression();

    // type of comparison being dealt with
    string compr = "";

    // check if the next token are one of the cases -> '==', '>=', '<=', '!='
    // return the left expression if none match
    if(at().tokenType == Lexer::Equals && next().tokenType == Lexer::Equals)
    {
        // eat the == and advance
        eat(); eat();

        // assign the comparison to be '==' 
        compr = "==";
        
    }else if(at().tokenType == Lexer::GreaterThan && next().tokenType == Lexer::Equals)
    {
        // eat the == and advance
        eat(); eat();
        
        // assign the comparison to be '>=' 
        compr = ">=";
    }else if(at().tokenType == Lexer::LessThan && next().tokenType == Lexer::Equals)
    {
        // eat the == and advance
        eat(); eat();

        // assign the comparison to be '<=' 
        compr = "<=";
    }else if(at().tokenType == Lexer::Exclamation && next().tokenType == Lexer::Equals)
    {
        // eat the == and advance
        eat(); eat();
        
        // assign the comparison to be '!='
        compr = "!=";
    }else if(at().tokenType == Lexer::GreaterThan || at().tokenType == Lexer::LessThan)
    {
        
        // assign the comparison to be either '>' or '<'
        compr = eat().value;
    }

    // check if the expression is of type binary comparison
    if(!compr.empty())
    {
        // parse the right side of the expression -> foo == *bar*
        unique_ptr<AST::Expression> right = ParseAdditiveExpression();
        
        // create a binary expression node
        auto binaryCompr = make_unique<AST::BinaryComparison>();
        
        // populate the values in the binary expression node
        binaryCompr->compr = compr;
        binaryCompr->left = move(left);
        binaryCompr->right = move(right);

        // return the binary expression node instead of forwarding the parsed left expression
        return binaryCompr;
    }

    return left;
}
