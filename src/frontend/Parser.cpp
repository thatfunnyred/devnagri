#include <iostream>
#include <memory>

#include "frontend/Parser.hpp"
#include "frontend/AST.hpp"
#include "frontend/Lexer.hpp"

Lexer::TOKEN Parser::at()
{
    return tokens[0];
}

Lexer::TOKEN Parser::next()
{
    return tokens.size() > 1 ? tokens[1] : tokens[0];
}

Lexer::TOKEN Parser::eat()
{
    Lexer::TOKEN tk = tokens[0];
    tokens.erase(tokens.begin());

    return tk;
}

Lexer::TOKEN Parser::expect(Lexer::TOKEN_TYPE type, string error)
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

unique_ptr<AST::IfStatement> Parser::ParseIfStatement()
{
    eat();

    expect(Lexer::OpenParen, "unexpected token found during parsing, expected '(' after IF statement.");

    auto stmt = ParseExpression();

    if(stmt->GetType() != AST::BinaryCompr)
    {
        cerr << "statement inside the IF statement should be of type binary comparison." << endl;
        exit(0);
    }
    
    auto ifStmt = make_unique<AST::IfStatement>();
    ifStmt->stmt = move(stmt);

    expect(Lexer::CloseParen, "unexpected token found while parsing, expected ')' at the end of IF statement.");

    expect(Lexer::OpenBrace, "Unexpected token found while parsing if statement expected open brace '{' following if statement.");
    
    auto bodyTRUE = make_unique<vector<unique_ptr<AST::Statement>>>();
    
    while(NotEof() && at().tokenType != Lexer::CloseBrace)
    {
        bodyTRUE->push_back(ParseStatement());
    }

    expect(Lexer::CloseBrace, "Unexpected token found while parsing function declaration expected closing brace '}' at the end of if statement.");

    ifStmt->bodyTRUE = move(bodyTRUE);

    if(at().tokenType != Lexer::Else)
    {
        return ifStmt;
    }

    eat();

    if(at().tokenType == Lexer::If)
    {
        ifStmt->bodyFALSE = make_unique<vector<unique_ptr<AST::Statement>>>();
        ifStmt->bodyFALSE.value()->push_back(ParseIfStatement());

        return ifStmt;
    }
    
    expect(Lexer::OpenBrace, "Unexpected token found while parsing if statement expected open brace '{' following else statement.");
    
    auto bodyFALSE = make_unique<vector<unique_ptr<AST::Statement>>>();
    
    while(NotEof() && at().tokenType != Lexer::CloseBrace)
    {
        bodyFALSE->push_back(ParseStatement());
    }

    expect(Lexer::CloseBrace, "Unexpected token found while parsing function declaration expected closing brace '}' at the end of else statement.");

    ifStmt->bodyFALSE = move(bodyFALSE);

    return ifStmt;
}

unique_ptr<AST::ForStatement> Parser::ParseForStatement()
{
    eat();

    expect(Lexer::OpenParen, "unexpected token found during parsing, expected '(' after FOR statement.");

    auto forStmt = make_unique<AST::ForStatement>();

    forStmt->defined = at().tokenType != Lexer::Let;
    // if(!forStmt->defined) eat();

    expect(Lexer::Let, "unexpected token found while parsing, expected LET for var definition");

    if(at().tokenType != Lexer::Identifier)
    {
        cerr << "unexpected token found while parsing, expected an identifier after FOR statement" << endl;
        exit(0);
    }

    forStmt->identifier = ParseExpression();

    expect(Lexer::Colon, "unexpected token found while parsing expect token of type colon after identifier in for statement.");

    forStmt->iterator = ParseExpression();

    expect(Lexer::CloseParen, "unexpected token found while parsing, expected ')' at the end of FOR statement.");

    expect(Lexer::OpenBrace, "Unexpected token found while parsing if statement expected open brace '{' following FOR statement.");

    forStmt->body = make_unique<vector<unique_ptr<AST::Statement>>>();
    
    while(NotEof() && at().tokenType != Lexer::CloseBrace)
    {
        forStmt->body.value()->push_back(ParseStatement());
    }

    expect(Lexer::CloseBrace, "Unexpected token found while parsing if statement expected close brace '}' at the end of FOR statement.");

    return forStmt;
}

unique_ptr<AST::WhileStatement> Parser::ParseWhileStatement()
{
    eat();

    expect(Lexer::OpenParen, "unexpected token found during parsing, expected '(' after WHILE statement.");

    auto stmt = ParseExpression();

    // if(stmt->GetType() != AST::BinaryCompr)
    // {
    //     cerr << "statement inside the WHILE statement should be of type binary comparison." << endl;
    //     exit(0);
    // }
    
    auto whileStmt = make_unique<AST::WhileStatement>();
    whileStmt->stmt = move(stmt);

    expect(Lexer::CloseParen, "unexpected token found while parsing, expected ')' at the end of WHILE statement.");

    expect(Lexer::OpenBrace, "Unexpected token found while parsing if statement expected open brace '{' following WHILE statement.");
    
    auto body = make_unique<vector<unique_ptr<AST::Statement>>>();
    
    while(NotEof() && at().tokenType != Lexer::CloseBrace)
    {
        body->push_back(ParseStatement());
    }

    whileStmt->body = move(body);

    expect(Lexer::CloseBrace, "Unexpected token found while parsing function declaration expected closing brace '}' at the end of WHILE statement.");

    return whileStmt;
}

unique_ptr<AST::FnDeclaration> Parser::ParseFnDeclaration()
{
    eat();

    string fnName = expect(Lexer::Identifier, "Unexpected token found while parsing function declaration expected function name.").value;

    auto args = ParseArgs();
    vector<string> params;

    for(const auto& arg : *args)
    {
        if(arg->GetType() != AST::Ident)
        {
            cerr << "Expected the arg of token type identifier, found otherwise while parsing." << endl;
            exit(0);
        }

        auto* ident = static_cast<AST::Identifier*>(arg.get());
        params.push_back(ident->symbol);
    }

    expect(Lexer::OpenBrace, "Unexpected token found while parsing function declaration expected open brace '{' following function declaration.").value;
    
    auto body = make_unique<vector<unique_ptr<AST::Statement>>>();
    
    while(NotEof() && at().tokenType != Lexer::CloseBrace)
    {
        body->push_back(ParseStatement());
    }
    
    expect(Lexer::CloseBrace, "Unexpected token found while parsing function declaration expected closing brace '}' at the end of function declaration.").value;

    auto fnDec = make_unique<AST::FnDeclaration>();
    fnDec->name = fnName;
    fnDec->parameters = params;
    fnDec->body = move(body);

    return fnDec;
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
        return ParseBinaryComparison();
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

unique_ptr<AST::Expression> Parser::ParseBinaryComparison()
{
    unique_ptr<AST::Expression> left = ParseAdditiveExpression();

    if(at().tokenType == Lexer::Equals && next().tokenType == Lexer::Equals)
    {
        eat();
        eat();
        const string compr = "==";

        unique_ptr<AST::Expression> right = ParseAdditiveExpression();
        
        auto newLeft = make_unique<AST::BinaryComparison>();
        newLeft->compr = compr;
        newLeft->left = move(left);
        newLeft->right = move(right);

        left = move(newLeft);
    }else if(at().tokenType == Lexer::GreaterThan && next().tokenType == Lexer::Equals)
    {
        eat();
        eat();
        const string compr = ">=";

        unique_ptr<AST::Expression> right = ParseAdditiveExpression();
        
        auto newLeft = make_unique<AST::BinaryComparison>();
        newLeft->compr = compr;
        newLeft->left = move(left);
        newLeft->right = move(right);

        left = move(newLeft);
    }else if(at().tokenType == Lexer::LessThan && next().tokenType == Lexer::Equals)
    {
        eat();
        eat();
        const string compr = "<=";

        unique_ptr<AST::Expression> right = ParseAdditiveExpression();
        
        auto newLeft = make_unique<AST::BinaryComparison>();
        newLeft->compr = compr;
        newLeft->left = move(left);
        newLeft->right = move(right);

        left = move(newLeft);
    }else if(at().tokenType == Lexer::Exclamation && next().tokenType == Lexer::Equals)
    {
        eat();
        eat();
        const string compr = "!=";

        unique_ptr<AST::Expression> right = ParseAdditiveExpression();
        
        auto newLeft = make_unique<AST::BinaryComparison>();
        newLeft->compr = compr;
        newLeft->left = move(left);
        newLeft->right = move(right);

        left = move(newLeft);
    }else if(at().tokenType == Lexer::GreaterThan || at().tokenType == Lexer::LessThan)
    {
        const string compr = eat().value;

        unique_ptr<AST::Expression> right = ParseAdditiveExpression();
        
        auto newLeft = make_unique<AST::BinaryComparison>();
        newLeft->compr = compr;
        newLeft->left = move(left);
        newLeft->right = move(right);

        left = move(newLeft);
    }

    return left;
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
    unique_ptr<AST::Expression> left = ParseCallMemberExpression();

    while(at().value == "*" || at().value == "/" || at().value == "%")
    {
        const string oper = eat().value;
        unique_ptr<AST::Expression> right = ParseCallMemberExpression();

        unique_ptr<AST::BinaryExpression> newLeft = make_unique<AST::BinaryExpression>();
        newLeft->left = move(left);
        newLeft->right = move(right);
        newLeft->oper = oper;

        left = move(newLeft);
    }

    return left;
}

unique_ptr<AST::Expression> Parser::ParseCallMemberExpression()
{
    unique_ptr<AST::Expression> member = ParseMemberExpression();
    
    if(at().tokenType == Lexer::OpenParen)
    {
        return ParseCallExpression(move(member));
    }

    return member;
}

unique_ptr<AST::Expression> Parser::ParseCallExpression(unique_ptr<AST::Expression> member)
{
    unique_ptr<AST::CallExpression> callExpr = make_unique<AST::CallExpression>();
    
    callExpr->caller = move(member);
    callExpr->args = ParseArgs();
    
    if(at().tokenType == Lexer::OpenParen)
    {
        return ParseCallExpression(move(callExpr));
    }
    
    return callExpr;
}

unique_ptr<vector<unique_ptr<AST::Expression>>> Parser::ParseArgs()
{
    expect(Lexer::OpenParen, "unexpected token found during parsing, expected '(' after function call.");
    
    auto args = at().tokenType == Lexer::CloseParen ? make_unique<vector<unique_ptr<AST::Expression>>>() : ParseArgsList();
    
    expect(Lexer::CloseParen, "unexpected token found during parsing, expected ')' after arguement list.");
    
    return args;
}

unique_ptr<vector<unique_ptr<AST::Expression>>> Parser::ParseArgsList()
{
    auto args = make_unique<vector<unique_ptr<AST::Expression>>>();
    args->push_back(ParseAssignmentExpression());
    
    while(NotEof() && at().tokenType == Lexer::Comma)
    {
        eat();
        
        args->push_back(ParseAssignmentExpression());
    }

    return args;
}

unique_ptr<AST::Expression> Parser::ParseMemberExpression()
{
    auto object = ParsePrimaryExpression();
    
    while(at().tokenType == Lexer::Dot || at().tokenType == Lexer::OpenBracket)
    {
        const Lexer::TOKEN opr = eat();
        bool isComputed = opr.tokenType != Lexer::Dot;
        unique_ptr<AST::Expression> property;
        
        if(!isComputed)
        {
            property = ParsePrimaryExpression();
            
            if(property->GetType() != AST::Ident)
            {
                cerr << "Cannot use dot operator without right hand sign being an identifier." << endl;
                exit(0);
            }
        }else{
            property = ParseExpression();
            
            expect(Lexer::CloseBracket, "unexpected token found during parsing, expected ']' after member expression.");
        }
        
        unique_ptr<AST::MemberExpression> memberExpr = make_unique<AST::MemberExpression>();
        memberExpr->object = move(object);
        memberExpr->property = move(property);
        memberExpr->computed = isComputed;
        
        object = move(memberExpr);
    }
    
    return object;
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
        case Lexer::String:
        {
            auto stringLit = make_unique<AST::StringLiteral>();
            stringLit->value = eat().value;
            
            return stringLit;
        }
        default:
            string value = tk.value;
            cerr << "unexpected token found in source during parsing! token: " << value << endl;
            exit(0);
    }
}