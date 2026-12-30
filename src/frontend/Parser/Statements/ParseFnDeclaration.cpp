#include "frontend/Parser.hpp"

// definition for ParseFnDeclaration, returns AST::FnDeclaration,
// creates a FnDeclaration AST node, follows the structure FN foo() {}
unique_ptr<AST::FnDeclaration> Parser::ParseFnDeclaration()
{

    // eat the FN keyword and advance
    eat();

    // expect an identifier as the function name, throw an error if none found
    string fnName = expect(Lexer::Identifier, "Unexpected token found while parsing function declaration expected function name.").value;

    // parse the parameters of the function
    auto args = ParseArgs();

    // create a vector of string
    vector<string> params;

    // loop through all the args 
    for(const auto& arg : args)
    {

        // check if the arg is of type identifier, VarDeclaration isn't supported yet
        if(arg->GetType() != AST::Ident)
        {

            // throw an error and exit with code SUCCESS
            cerr << "Expected the param of token type identifier, found otherwise while parsing." << endl;
            exit(0);
        }

        // static cast the arg as an identifier node, and push it's symbol to the params
        auto* ident = static_cast<AST::Identifier*>(arg.get());
        params.push_back(ident->symbol);
    }

    // expect an '{' for the start of the function body
    expect(Lexer::OpenBrace, "Unexpected token found while parsing function declaration expected open brace '{' following function declaration.").value;
    
    // create the FnDeclaration node
    auto fnDec = make_unique<AST::FnDeclaration>();
    fnDec->name = move(fnName);
    fnDec->parameters = params;

    // loop through the tokens until EndOfFile or the body has ended with '}'
    while(NotEof() && at().tokenType != Lexer::CloseBrace)
    {

        // parse the statement and push it to the body of FnDeclaration  
        fnDec->body.push_back(ParseStatement());
    }
    
    // expect a '}' for the end of function body, throw an error if doesn't exist
    expect(Lexer::CloseBrace, "Unexpected token found while parsing function declaration expected closing brace '}' at the end of function declaration.").value;

    return fnDec;
}
