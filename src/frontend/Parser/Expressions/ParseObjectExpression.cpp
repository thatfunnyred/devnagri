#include "frontend/Parser.hpp"

// definition for ParseObjectExpression, returns AST::Expression,
// checks if the current tokens are inside {}, and makes them a 
// object, if they do.
unique_ptr<AST::Expression> Parser::ParseObjectExpression()
{
    // check if the current token is of type open brace '{'
    // if not, pass forward the ParseBinaryExpression
    if(at().tokenType != Lexer::OpenBrace)
    {
        return ParseBinaryComparison();
    }

    // eat '{' and advance to the next token
    eat();

    // create a node for the object expression
    auto obj = make_unique<AST::ObjectLiteral>();

    // loop through the tokens unless end of file or a close brace
    // is reached
    while(NotEof() && at().tokenType != Lexer::CloseBrace)
    {
        // look for an identifier and throw error if none exist, {foo: bat} -> foo is an identifier
        const string key = expect(Lexer::Identifier, "Expected token type identifier at Object Literal, expected identifier.").value;

        // create a property node and assign the identifier as the key
        auto prop = make_unique<AST::Property>();
        prop->key = key;

        //  check if a comma exists after the identifier -> { foo, } {foo, bar}
        if(at().tokenType == Lexer::Comma)
        {
            // eat the comma, and push back the property as it
            // is not defined, check at eval if a variable exists with
            // the same name, and assign its value to the current property
            eat();
            obj->properties.push_back(move(prop));

            continue;
        
        // check if a closing brace exist -> { foo }
        }else if(at().tokenType == Lexer::CloseBrace)
        {
            
            // push back the property and kill the loop
            obj->properties.push_back(move(prop));
            break;
        }

        // if no comma or closing brace was found, check if there exsits ':' for assignment of the key
        // throw error if none found
        expect(Lexer::Colon, "Expected token type identifier at Object Literal, expected colon ':'.");
        
        // assign ParseExpression for the value after ':' -> { foo: value }
        unique_ptr<AST::Expression> value = ParseExpression();

        // move the current parsed value to the creted property node
        prop->value = move(value);

        // check if a closing brace exists, if not then check for a comma -> {foo: bar,}
        if(at().tokenType != Lexer::CloseBrace)
        {

            // expect a comma, if none exists then throw an error
            expect(Lexer::Comma, "Expect token comma or closing brace, none found in object literal.");
        }
    }

    // check if the closing brace exists -> {foo: bar,}, {foo: bar}
    // throw an error if not found
    expect(Lexer::CloseBrace, "Expected token closing brace at the end of the object literal, none found.");

    return obj;
}
