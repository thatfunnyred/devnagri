#include <iostream>
#include <memory>

#include "Parser.hpp"
#include "AST.hpp"
#include "Lexer.hpp"

using namespace std;

Lexer::TOKEN Parser::at()
{
    return tokens[0];
}

Lexer::TOKEN Parser::eat()
{
    Lexer::TOKEN tk = tokens[0];
    tokens.erase(tokens.begin());

    return tk;
}

Lexer::TOKEN Parser::expect(Lexer::TOKEN_TYPE type, std::string error)
{
    Lexer::TOKEN tk = tokens[0];
    if(tk.tokenType == type)
    {
        return eat();
    }

    cerr << error << endl;
    exit(0);
    return tk;
}

bool Parser::NotEof()
{
    return tokens[0].tokenType != Lexer::Eof;
}

unique_ptr<AST::Program> Parser::ProduceAST(const string& sourceCode) 
{
    Lexer lexer;
    tokens = lexer.Tokenize(sourceCode);

    unique_ptr<AST::Program> program = make_unique<AST::Program>();

    while(NotEof())
    {
        program->body.push_back(ParseStatement());
    }

    return program;
}

unique_ptr<AST::Statement> Parser::ParseStatement()
{
    //skip for now;
    
    return ParseExpression();
}

unique_ptr<AST::Expression> Parser::ParseExpression()
{
    return ParseAdditiveExpression();
}

unique_ptr<AST::Expression> Parser::ParseAdditiveExpression()
{
    unique_ptr<AST::Expression> left = ParseMultiplicativeExpression();

    while(at().value == "+" || at().value == "-")
    {
        const string oper = eat().value;
        unique_ptr<AST::Expression> right = ParseMultiplicativeExpression();

        unique_ptr<AST::BinaryExpression> newLeft = make_unique<AST::BinaryExpression>();
        newLeft->left = move(left);
        newLeft->right = move(right);
        newLeft->oper = oper;

        left = move(newLeft);
    }

    return left;
}

unique_ptr<AST::Expression> Parser::ParseMultiplicativeExpression()
{
    unique_ptr<AST::Expression> left = ParsePrimaryExpression();

    while(at().value == "*" || at().value == "/" || at().value == "%")
    {
        const string oper = eat().value;
        unique_ptr<AST::Expression> right = ParsePrimaryExpression();

        unique_ptr<AST::BinaryExpression> newLeft = make_unique<AST::BinaryExpression>();
        newLeft->left = move(left);
        newLeft->right = move(right);
        newLeft->oper = oper;

        left = move(newLeft);
    }

    return left;
}

unique_ptr<AST::Expression> Parser::ParsePrimaryExpression()
{
    const Lexer::TOKEN_TYPE tk = at().tokenType;

    switch(tk)
    {
        case Lexer::Identifier:
        {
            unique_ptr<AST::Identifier> identifier = make_unique<AST::Identifier>();
            identifier->symbol = eat().value;
            return identifier;
        }
        case Lexer::Number:
        {
            unique_ptr<AST::NumericLiteral> numLit = make_unique<AST::NumericLiteral>();
            numLit->value = stoi(eat().value);
            return numLit;
        }
        case Lexer::OpenParen:
        {
            eat();
            unique_ptr<AST::Expression> value = ParseExpression();
            expect(Lexer::CloseParen, "Unexpected Token found in source code while parsing. Expected Closing Parethesis.");
            return value;
        }
        default:
            cerr << "unexpected token found in source during parsing!" << endl;
            exit(0);
    }
}