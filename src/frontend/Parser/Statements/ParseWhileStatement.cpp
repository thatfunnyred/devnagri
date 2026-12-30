#include "frontend/Parser.hpp"

// definition for ParseWhileStatement, returns AST::WhileStatement,
// creates a WhileStatement AST node, follows the structure WHILE(foo) {} 
unique_ptr<AST::WhileStatement> Parser::ParseWhileStatement()
{

    // eat the WHILE keyword -> **WHILE**(foo) {}
    eat();

    // expect '(' after the WHILE keyword, throw an error if none found -> WHILE**(**foo) {}
    expect(Lexer::OpenParen, "unexpected token found during parsing, expected '(' after WHILE statement.");
    
    // create a WhileStatement node    
    auto whileStmt = make_unique<AST::WhileStatement>();
    
    // parse and assign the expression to WhileStatement expr
    whileStmt->expr = ParseExpression();
    
    // expect ')' after the while expr, throw an error if none found -> WHILE(foo**)** {}
    expect(Lexer::CloseParen, "unexpected token found while parsing, expected ')' at the end of WHILE statement.");
    
    // expect '{' after the while expr, throw an error if none found -> WHILE(foo) **{**}
    expect(Lexer::OpenBrace, "Unexpected token found while parsing if statement expected open brace '{' following WHILE statement.");
    
    // loop through the tokens until EndOfFile or a '}'
    while(NotEof() && at().tokenType != Lexer::CloseBrace)
    {
        
        // parse and push the statement to while body
        whileStmt->body.push_back(ParseStatement());
    }
    
    // expect '}' after the while body, throw an error if none found -> WHILE(foo) {**}**
    expect(Lexer::CloseBrace, "Unexpected token found while parsing function declaration expected closing brace '}' at the end of WHILE statement.");

    return whileStmt;
}
