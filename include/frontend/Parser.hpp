#pragma once

#include "frontend/Lexer.hpp"
#include "AST.hpp"

#include <vector>
#include <iostream>

#include <memory>

using namespace std;

class Parser {
    private:

        // vector of tokens from tokenize in Lexer.cpp
        vector<Lexer::TOKEN> tokens;

        // check if the current token type is of type ENDOFFILE
        bool NotEof();

        // returns the current token 
        Lexer::TOKEN at();
        
        // return the next token
        Lexer::TOKEN next();

        // returns the current token and removes it from vector<Lexer::TOKEN>
        Lexer::TOKEN eat();

        // expects a specific token, erases if exists and returns it's value if it exists, 
        // or else throws an error and exits with code SUCCESS
        Lexer::TOKEN expect(Lexer::TOKEN_TYPE type, string error);
        
        // functions to parse statements and convert them into AST
        unique_ptr<AST::Statement> ParseStatement();
        unique_ptr<AST::VarDeclaration> ParseVarDeclaration();
        unique_ptr<AST::FnDeclaration> ParseFnDeclaration();
        unique_ptr<AST::IfStatement> ParseIfStatement();
        unique_ptr<AST::WhileStatement> ParseWhileStatement();
        unique_ptr<AST::ForStatement> ParseForStatement();
        
        // functions to parse expression and convert them into AST
        unique_ptr<AST::Expression> ParseExpression();
        unique_ptr<AST::Expression> ParseAssignmentExpression();
        unique_ptr<AST::Expression> ParseBinaryComparison();
        unique_ptr<AST::Expression> ParseObjectExpression();
        unique_ptr<AST::Expression> ParsePrimaryExpression();
        unique_ptr<AST::Expression> ParseAdditiveExpression();
        unique_ptr<AST::Expression> ParseMultiplicativeExpression();
        unique_ptr<AST::Expression> ParseCallMemberExpression();
        unique_ptr<AST::Expression> ParseCallExpression(unique_ptr<AST::Expression> member);
        unique_ptr<AST::Expression> ParseMemberExpression();

        // functions to parse 
        vector<unique_ptr<AST::Expression>> ParseArgs();

    public:
        unique_ptr<AST::Program> ProduceAST(const string& sourceCode);

};