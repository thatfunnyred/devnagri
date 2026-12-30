#include "frontend/Parser.hpp"

// definition for ParsePrimaryExpression, returns AST::Expression,
// goes through all the base expression and creates AST node for the token
unique_ptr<AST::Expression> Parser::ParsePrimaryExpression()
{

    // get the current token
    const Lexer::TOKEN tk = at();
    
    // switch for the token type of the current token to match with known tokens
    switch(tk.tokenType)
    {

        // IDENTIFIER
        case Lexer::Identifier:
        {

            // create an identifier node
            auto identifier = make_unique<AST::Identifier>();
            
            // eat the current token and assign the symbol for the identifier node
            identifier->symbol = eat().value;

            return identifier;
        }

        // NUMBER
        case Lexer::Number:
        {
            // create an numeric literal node
            auto numLit = make_unique<AST::NumericLiteral>();

            // eat and assign the value to the numeric node, after converting the string to number
            numLit->value = stoi(eat().value);
            return numLit;
        }

        // STRING
        case Lexer::String:
        {

            // create an string literal node
            auto stringLit = make_unique<AST::StringLiteral>();

            // eat and assign the value to the string node,
            stringLit->value = eat().value;
            
            return stringLit;
        }

        // OPEN PAREN
        case Lexer::OpenParen:
        {
            // eat the '(' token and advance
            eat();

            // parse everything inside the parenthesis, it should be an expression
            unique_ptr<AST::Expression> value = ParseExpression();

            // expect a '(' at the end or else throw an error 
            expect(Lexer::CloseParen, "Unexpected Token found in source code while parsing. Expected Closing Parethesis.");
            
            return value;
        }

        // DEFAULT
        default:
        {
            // save the current token value into a string
            string value = tk.value;

            // throw an error and exit with code SUCCESS
            cerr << "unexpected token found in source during parsing! token: " << value << endl;
            exit(0);
        }
            
    }
}