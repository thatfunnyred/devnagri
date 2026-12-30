#include "frontend/Parser.hpp"

// definition for ParseMemberExpression, returns AST::Expression,
// checks if the current expression is of type member expression -> foo.bar, foo["bar"]
// returns a MemberExpression node if true
unique_ptr<AST::Expression> Parser::ParseMemberExpression()
{

    // passes the current token to be parsed by ParsePrimaryExpression
    unique_ptr<AST::Expression> obj = ParsePrimaryExpression();
    
    // loop through until encountered a token which isn't dot '.' or open bracket '[' -> foo.bar.baz, foo["bar"]["baz"]
    while(at().tokenType == Lexer::Dot || at().tokenType == Lexer::OpenBracket)
    {

        // eat the current token, check if it is a dot, and
        // assign computed if not '.' case
        bool isComputed = eat().tokenType != Lexer::Dot;
        
        // create a Expression node for property of the MemberExpression
        unique_ptr<AST::Expression> property;
        
        // check if it is computed, pass through ParsePrimaryExpression if it is -> foo.bar, foo should contain bar as a property
        if(!isComputed)
        {

            // pass the property through ParsePrimaryExpression as it is pre-defined
            property = ParsePrimaryExpression();
            
            // if property isn't of type identifier -> foo.123
            if(property->GetType() != AST::Ident)
            {
                // throw an error and exit with code SUCCESS
                cerr << "Cannot use dot operator without right hand sign being an identifier." << endl;
                exit(0);
            }

        // pass through ParseExpression if it isn't pre computed -> foo["bar"] also can be foo[GetName()]
        }else{

            // pass the property through ParseExpression as it isn't pre-defined
            property = ParseExpression();
            
            // expect a closing bracket after the computing step -> foo[GetName()**]**
            expect(Lexer::CloseBracket, "unexpected token found during parsing, expected ']' after member expression.");
        }
        
        // create a new MemberExpression node
        auto memberExpr = make_unique<AST::MemberExpression>();
        
        // populate the values of the MemberExpression
        memberExpr->object = move(obj);
        memberExpr->property = move(property);
        memberExpr->computed = isComputed;
        
        // assigning the obj the new MemberExpression node
        obj = move(memberExpr);
    }
    
    return obj;
}

