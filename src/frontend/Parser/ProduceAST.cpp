#include "frontend/Parser.hpp"

// definition for ProduceAST, returns AST::Program, the base of all AST nodes
// args: string source code
unique_ptr<AST::Program> Parser::ProduceAST(const string& sourceCode) 
{
    Lexer lexer;

    // tokenize the source code by passing it to the tokenizer function in Lexer.cpp
    tokens = lexer.Tokenize(sourceCode);

    // create an AST node for the program
    unique_ptr<AST::Program> program = make_unique<AST::Program>();

    // loop through all the tokens until EndOfFile
    while(NotEof())
    {

        // parse and push back the code statement.
        program->body.push_back(ParseStatement());
    }

    return program;
}
