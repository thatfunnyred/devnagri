#include "frontend/Parser.hpp"

// definition for ParseForStatement, returns AST::ForStatement,
// creates a ForStatement AST node, follows the structure FOR(LET foo : bar) {} 
unique_ptr<AST::ForStatement> Parser::ParseForStatement()
{

    // eat the FOR keyword -> **FOR**(LET foo : bar) {}
    eat();

    // expect '(' after the FOR keyword, throw an error if none found -> FOR**(**LET foo : bar) {}
    expect(Lexer::OpenParen, "unexpected token found during parsing, expected '(' after FOR statement.");

    // create a ForStatement node
    auto forStmt = make_unique<AST::ForStatement>();

    // check if the for statement contains a defined variable to be iterated FOR(**LET** foo : bar) {}
    forStmt->defined = at().tokenType != Lexer::Let;

    // if(!forStmt->defined) eat();

    // expect 'LET' keyword in for expr, throw an error if none found -> FOR(**LET** foo : bar) {} 
    // TODO: remove this restriction
    expect(Lexer::Let, "unexpected token found while parsing, expected LET for var definition");

    // check if the token after LET is of type identifier ->  FOR(LET **foo** : bar) {} 
    if(at().tokenType != Lexer::Identifier)
    {

        // throw an error and exit with code SUCCESS if none found
        cerr << "unexpected token found while parsing, expected an identifier after FOR statement" << endl;
        exit(0);
    }

    // parse the identifier and assign ForStatement identifier to it
    forStmt->identifier = ParseExpression();

    // expect ':' after the identifier, throw an error if none found -> FOR(LET foo **:** bar) {}
    expect(Lexer::Colon, "unexpected token found while parsing expect token of type colon after identifier in for statement.");
    
    // parse and assign the iterator to the iterator field of ForStatement
    forStmt->iterator = ParseExpression();
    
    // expect ')' after the iterator, throw an error if none found -> FOR(LET foo : bar**)** {}
    expect(Lexer::CloseParen, "unexpected token found while parsing, expected ')' at the end of FOR statement.");
    
    // expect '{' after the for expression, throw an error if none found -> FOR(LET foo : bar) **{**}
    expect(Lexer::OpenBrace, "Unexpected token found while parsing if statement expected open brace '{' following FOR statement.");
    
    // loop through the tokens until it is EndOfFile or a '}'
    while(NotEof() && at().tokenType != Lexer::CloseBrace)
    {
        
        // parse and push the statement to ForStatement body
        forStmt->body.push_back(ParseStatement());
    }
    
    // expect '}' after the for body, throw an error if none found -> FOR(LET foo : bar) {**}**
    expect(Lexer::CloseBrace, "Unexpected token found while parsing if statement expected close brace '}' at the end of FOR statement.");

    return forStmt;
}
