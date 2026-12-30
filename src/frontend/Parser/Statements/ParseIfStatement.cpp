#include "frontend/Parser.hpp"

// definition for ParseIfStatement, returns AST::IfStatement,
// creates a IfStatement AST node, follows the structure IF(foo) {} ELSE {}
unique_ptr<AST::IfStatement> Parser::ParseIfStatement()
{

    // eat the IF keyword and advance -> **IF**(foo) {}
    eat();

    // expect '(' after the IF keyword, throw an error if none found -> IF**(**foo) {}
    expect(Lexer::OpenParen, "unexpected token found during parsing, expected '(' after IF statement.");

    // create an IfStatement node
    auto ifStmt = make_unique<AST::IfStatement>();
    
    // parse and assign it to the expression inside the statement
    ifStmt->expr = ParseExpression();

    // expect ')' after the if statement expression, throw an error if none found -> IF(foo**)** {}
    expect(Lexer::CloseParen, "unexpected token found while parsing, expected ')' at the end of IF statement.");

    // expect '{' after the if statement, throw an error if none found -> IF(foo) **{**}
    expect(Lexer::OpenBrace, "Unexpected token found while parsing if statement expected open brace '{' following if statement.");
    
    // loop through the tokens until it is EndOfFile or '}'
    while(NotEof() && at().tokenType != Lexer::CloseBrace)
    {

        // parse and push the statements into the TRUE case of the if body
        ifStmt->bodyTRUE.push_back(ParseStatement());
    }

    // expect '}' after the if body, throw an error if none found -> IF(foo) {**}**
    expect(Lexer::CloseBrace, "Unexpected token found while parsing function declaration expected closing brace '}' at the end of if statement.");

    // check if the current token is ELSE, return the statement with no FALSE case, if none found -> IF(foo) {}
    if(at().tokenType != Lexer::Else)
    {

        // return the if statement with no FALSE case
        return ifStmt;
    }

    // eat the ELSE keyword
    eat();

    // check if the current token is IF, return the statement with if statement as the FALSE case -> IF(foo) {} ELSE **IF**(foo) {}
    if(at().tokenType == Lexer::If)
    {
        
        // parse and push the If statement into the FALSE case of the if body
        ifStmt->bodyFALSE.push_back(ParseIfStatement());

        // return the if statement
        return ifStmt;
    }
    
    // expect '{' after the ELSE keyword, throw an error if none found -> IF(foo) {} ELSE **{**}
    expect(Lexer::OpenBrace, "Unexpected token found while parsing if statement expected open brace '{' following else statement.");
    
    // loop through the tokens until it is EndOfFile or '}'
    while(NotEof() && at().tokenType != Lexer::CloseBrace)
    {

        // parse and push the statements into the FALSE case of the if body
        ifStmt->bodyFALSE.push_back(ParseStatement());
    }
    
    // expect '}' after the else body, throw an error if none found -> IF(foo) {} ELSE {**}**
    expect(Lexer::CloseBrace, "Unexpected token found while parsing function declaration expected closing brace '}' at the end of else statement.");

    return ifStmt;
}
