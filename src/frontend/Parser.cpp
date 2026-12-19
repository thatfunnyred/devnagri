#include <iostream>
#include <memory>

#include "frontend/Parser.hpp"
#include "frontend/AST.hpp"
#include "frontend/Lexer.hpp"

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
    switch(at().tokenType)
    {
        case Lexer::Let:
        case Lexer::Const:
            return ParseVarDeclaration();
        default: 
            return ParseExpression();
    }
}

unique_ptr<AST::VarDeclaration> Parser::ParseVarDeclaration()
{
    bool isConstant = eat().tokenType == Lexer::Const;
    string identifier = expect(Lexer::Identifier, "Expected an identifier after declaration key word, none found.").value;

    unique_ptr<AST::VarDeclaration> varDec = make_unique<AST::VarDeclaration>();
    varDec->identifier = identifier;  
    varDec->isConstant = isConstant;

    if(eat().tokenType != Lexer::Equals)
    {
        if(isConstant) 
        {
            cerr << "Cannot leave a constant variable undefined.";
            exit(0);
        }

        varDec->value = nullopt;

        return varDec;
    }

    varDec->value = ParseExpression();
    return varDec;
}

unique_ptr<AST::Expression> Parser::ParseExpression()
{
    return ParseAssignmentExpression();
}

unique_ptr<AST::Expression> Parser::ParseAssignmentExpression()
{
    unique_ptr<AST::Expression> left = ParseObjectExpression();

    if(at().tokenType == Lexer::Equals)
    {
        eat();
        unique_ptr<AST::Expression> value = ParseAssignmentExpression();

        auto assignmentExpr = make_unique<AST::AssignmentExpression>();
        assignmentExpr->assigne = move(left);
        assignmentExpr->value = move(value);

        return assignmentExpr;
    }

    return left;
}

unique_ptr<AST::Expression> Parser::ParseObjectExpression()
{
    // { Prop[] }
    if(at().tokenType != Lexer::OpenBrace)
    {
        return ParseAdditiveExpression();
    }

    eat();
    auto properties = make_unique<vector<unique_ptr<AST::Property>>>();

    while(NotEof() && at().tokenType != Lexer::CloseBrace)
    {
        const string key = expect(Lexer::Identifier, "Expected token type identifier at Object Literal, expected identifier.").value;

        unique_ptr<AST::Property> prop = make_unique<AST::Property>();
        prop->key = key;

        // { Prop, }, { Prop }
        if(at().tokenType == Lexer::Comma)
        {
            // eat comma and advance
            eat();
            properties->push_back(move(prop));

            continue;
        }else if(at().tokenType == Lexer::CloseBrace)
        {
            properties->push_back(move(prop));

            continue;
        }

        expect(Lexer::Colon, "Expected token type identifier at Object Literal, expected colon ':'.");
        unique_ptr<AST::Expression> value = ParseExpression();

        prop->value = move(value);
        properties->push_back(move(prop));

        if(at().tokenType != Lexer::CloseBrace)
        {
            expect(Lexer::Comma, "Expect token comma or closing brace, none found in object literal.");
        }
    }

    expect(Lexer::CloseBrace, "Expected token closing brace at the end of the object literal, none found.");

    unique_ptr<AST::ObjectLiteral> obj = make_unique<AST::ObjectLiteral>();
    obj->properties = move(properties);

    return obj;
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
    const Lexer::TOKEN tk = at();

    switch(tk.tokenType)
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
            string value = tk.value;
            cerr << "unexpected token found in source during parsing!" << value << endl;
            exit(0);
    }
}