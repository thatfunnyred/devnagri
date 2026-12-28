#pragma once
#include <vector>
#include "frontend/Lexer.hpp"
#include "AST.hpp"

#include <memory>

using namespace std;

class Parser {
    private:
        vector<Lexer::TOKEN> tokens;

        bool NotEof();
        Lexer::TOKEN at();
        Lexer::TOKEN next();
        Lexer::TOKEN eat();
        Lexer::TOKEN expect(Lexer::TOKEN_TYPE type, string error);
        
        unique_ptr<AST::Statement> ParseStatement();
        unique_ptr<AST::Expression> ParseExpression();
        unique_ptr<AST::Expression> ParseAssignmentExpression();
        unique_ptr<AST::Expression> ParseObjectExpression();
        unique_ptr<AST::VarDeclaration> ParseVarDeclaration();
        unique_ptr<AST::FnDeclaration> ParseFnDeclaration();
        unique_ptr<AST::IfStatement> ParseIfStatement();
        unique_ptr<AST::WhileStatement> ParseWhileStatement();
        unique_ptr<AST::ForStatement> ParseForStatement();
        unique_ptr<AST::Expression> ParsePrimaryExpression();
        unique_ptr<AST::Expression> ParseAdditiveExpression();
        unique_ptr<AST::Expression> ParseMultiplicativeExpression();
        unique_ptr<AST::Expression> ParseCallMemberExpression();
        unique_ptr<AST::Expression> ParseCallExpression(unique_ptr<AST::Expression> member);
        unique_ptr<AST::Expression> ParseMemberExpression();
        unique_ptr<AST::Expression> ParseStringLiteral();
        unique_ptr<vector<unique_ptr<AST::Expression>>> ParseArgs();
        unique_ptr<vector<unique_ptr<AST::Expression>>> ParseArgsList();
        unique_ptr<AST::Expression> ParseBinaryComparison();

    public:
        unique_ptr<AST::Program> ProduceAST(const string& sourceCode);

};