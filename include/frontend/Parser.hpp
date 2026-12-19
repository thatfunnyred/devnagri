#pragma once
#include <vector>
#include "frontend/Lexer.hpp"
#include "AST.hpp"

#include <memory>

class Parser {
    private:
        std::vector<Lexer::TOKEN> tokens;

        bool NotEof();
        Lexer::TOKEN at();
        Lexer::TOKEN eat();
        Lexer::TOKEN expect(Lexer::TOKEN_TYPE type, std::string error);
        
        std::unique_ptr<AST::Statement> ParseStatement();
        std::unique_ptr<AST::Expression> ParseExpression();
        std::unique_ptr<AST::Expression> ParseAssignmentExpression();
        std::unique_ptr<AST::Expression> ParseObjectExpression();
        std::unique_ptr<AST::VarDeclaration> ParseVarDeclaration();
        std::unique_ptr<AST::Expression> ParsePrimaryExpression();
        std::unique_ptr<AST::Expression> ParseAdditiveExpression();
        std::unique_ptr<AST::Expression> ParseMultiplicativeExpression();

    public:
        std::unique_ptr<AST::Program> ProduceAST(const std::string& sourceCode);

};