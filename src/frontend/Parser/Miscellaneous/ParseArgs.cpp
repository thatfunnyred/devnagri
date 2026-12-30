#include "frontend/Parser.hpp"

// definition for ParseArgs, returns a vector of expressions,
// checks for all the args in the parenthesis -> '(...args)'
vector<unique_ptr<AST::Expression>> Parser::ParseArgs()
{

    // expect an '(', throw an error if not found -> **(**...args)
    expect(Lexer::OpenParen, "unexpected token found during parsing, expected '(' after function call.");
    
    // create a vector of expressions
    vector<unique_ptr<AST::Expression>> args;

    // if there is no ')' then parse further list or just return an empty list -> ()
    if(at().tokenType != Lexer::CloseParen) 
    {

        // parse and push back the first arg to args list
        args.push_back(ParseAssignmentExpression());
        
        // loop through the tokens until it isnt EndOfFile, or a comma token
        while(NotEof() && at().tokenType == Lexer::Comma)
        {
            // eat the comma and advance
            eat();
            
            // parse and push back the arg to args list
            args.push_back(ParseAssignmentExpression());
        }
    }
    
    // expect an '(', throw an error if not found -> (...args**)**
    expect(Lexer::CloseParen, "unexpected token found during parsing, expected ')' after arguement list.");
    
    return args;
}
