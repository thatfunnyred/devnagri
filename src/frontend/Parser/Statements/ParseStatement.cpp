#include "frontend/Parser.hpp"

// definition for ParseStatement, returns AST::Statement, checks for the type of the current token,
// and serves it forward accordingly
unique_ptr<AST::Statement> Parser::ParseStatement()
{
    
    // switch for token type and match
    switch(at().tokenType)
    {
        case Lexer::Let:
        case Lexer::Const:
            return ParseVarDeclaration();
        case Lexer::Fn:
            return ParseFnDeclaration();
        case Lexer::If:
            return ParseIfStatement();
        case Lexer::For:
            return ParseForStatement();
        case Lexer::While:
            return ParseWhileStatement();
        default: 
            return ParseExpression();
    }
}
