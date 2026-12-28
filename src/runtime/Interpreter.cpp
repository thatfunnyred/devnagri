#include <iostream>
#include <memory>
#include <vector>

#include "runtime/Interpreter.hpp"
#include "runtime/Values.hpp"
#include "frontend/AST.hpp"

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateProgram(AST::Program* program, Environment* env)
{
    unique_ptr<Values::RuntimeVal> lastEval = Values::MAKE_NULL();

    for(int i = 0; i < program->body.size(); i++)
    {
        lastEval = Evaluate(program->body[i].get(), env);
    }

    return lastEval;
}

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateVarDeclaration(AST::VarDeclaration* varDec, Environment* env)
{
    // FIX AND ADD DEFAULT VALUES TO VARIABLES
    auto value = varDec->value.has_value() ? Evaluate(varDec->value.value().get(), env) : Values::MAKE_NULL();

    return env->DeclareVar(varDec->identifier, value->Clone(), varDec->isConstant);
}

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateFnDeclaration(AST::FnDeclaration* fnDec, Environment* env)
{
    auto fn = make_unique<Values::FnVal>();

    fn->name = fnDec->name;
    fn->body = fnDec->CloneBody();
    fn->parameters = fnDec->parameters;
    fn->declarationEnv = env;

    env->DeclareVar(fnDec->name, fn->Clone(), true);

    return fn;
}

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateIfStatement(AST::IfStatement* ifStmt, Environment* env)
{
    unique_ptr<Values::RuntimeVal> value = Evaluate(ifStmt->stmt.get(), env);

    if(value->GetType() != Values::BoolValue)
    {
        cerr << "The statement inside a if block should be of type boolean, unexpected statement given." << endl;
        exit(0);
    }

    auto boolStmt = static_cast<Values::BoolVal*>(value.get());
    if(boolStmt->value && ifStmt->bodyTRUE.has_value())
    {
        unique_ptr<Values::RuntimeVal> result = Values::MAKE_NULL();
        const auto scopeTRUE = make_unique<Environment>(env);
        for(const auto& stmt : *ifStmt->bodyTRUE.value())
        {
            result = move(Evaluate(stmt.get(), scopeTRUE.get())); 
        }

        return result;
    }else if(!boolStmt->value && ifStmt->bodyFALSE.has_value())
    {
        unique_ptr<Values::RuntimeVal> result = Values::MAKE_NULL();
        const auto scopeTRUE = make_unique<Environment>(env);
        for(const auto& stmt : *ifStmt->bodyFALSE.value())
        {
            result = move(Evaluate(stmt.get(), scopeTRUE.get())); 
        }

        return result;
    }

    return Values::MAKE_NULL();
}

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateForStatement(AST::ForStatement* forStmt, Environment* env)
{
    // if(!forStmt->defined)
    // {
        auto* identNode = static_cast<AST::Identifier*>(forStmt->identifier.get());
        env->DeclareVar(identNode->symbol, Values::MAKE_NUMBER(0), false);
    // }

    auto iteratorVal = Evaluate(forStmt->iterator.get(), env);

    if(iteratorVal->GetType() != Values::NumberValue)
    {
        cerr << "expected a numeric value for iterator in for statement." << endl;
        exit(0);
    }

    auto* iteratorNumVal = static_cast<Values::NumberVal*>(iteratorVal.get());

    int i = 0;
    while(i < iteratorNumVal->value)
    {
        const auto scope = make_unique<Environment>(env);
        for(const auto& stmt : *forStmt->body.value())
        {
            Evaluate(stmt.get(), scope.get()); 
        }
        
        auto* numVal = static_cast<Values::NumberVal*>(env->LookupVar(identNode->symbol).get());
        i = numVal->value + 1;
        env->AssignVar(identNode->symbol, Values::MAKE_NUMBER(i));
    }

    return Values::MAKE_NULL();
}

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateWhileStatement(AST::WhileStatement* whileStmt, Environment* env)
{
    auto value = Evaluate(whileStmt->stmt.get(), env);

    if(value->GetType() != Values::BoolValue)
    {
        cerr << "The statement inside a if block should be of type boolean, unexpected statement given." << endl;
        exit(0);
    }

    auto* boolVal = static_cast<Values::BoolVal*>(value.get());
    bool stmtVal = boolVal->value;

    while(stmtVal)
    {
        const auto scope = make_unique<Environment>(env);
        if(!whileStmt->body.has_value()) break;

        for(const auto& stmt : *whileStmt->body.value())
        {
            Evaluate(stmt.get(), scope.get()); 
        }
        
        auto updatedValue = Evaluate(whileStmt->stmt.get(), env);
        auto* updatedBoolVal = static_cast<Values::BoolVal*>(updatedValue.get());
        stmtVal = updatedBoolVal->value;
    }

    return Values::MAKE_NULL();
}

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateObjectExpression(AST::ObjectLiteral* objNode, Environment* env)
{
    auto properties = make_unique<unordered_map<string, unique_ptr<Values::RuntimeVal>>>();

    for(int i = 0; i < objNode->properties->size(); i++)
    {
        auto& prop = *objNode->properties->at(i);
        if(prop.value.has_value())
        {
            properties->insert_or_assign(prop.key, move(Evaluate(prop.value.value().get(), env)));

            continue;
        }

        properties->insert_or_assign(prop.key, move(env->LookupVar(prop.key)));
    }
    
    auto obj = make_unique<Values::ObjectVal>();
    obj->properties = move(properties);
    return obj;
}

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateBinaryComparison(AST::BinaryComparison* binaryCompr, Environment* env)
{
    const unique_ptr<Values::RuntimeVal> lhs = Evaluate(binaryCompr->left.get(), env);
    const unique_ptr<Values::RuntimeVal> rhs = Evaluate(binaryCompr->right.get(), env);

    auto boolVal = make_unique<Values::BoolVal>();

    if(lhs->GetType() == Values::NumberValue && rhs->GetType() == Values::NumberValue)
    {
        auto* numLHS = static_cast<Values::NumberVal*>(lhs.get());
        auto* numRHS = static_cast<Values::NumberVal*>(rhs.get());
        string compr = binaryCompr->compr;

        if(compr == "==")
        {
            boolVal->value = numLHS->value == numRHS->value;
        }else if(compr == ">=")
        {
            boolVal->value = numLHS->value >= numRHS->value;
        }else if(compr == "<=")
        {
            boolVal->value = numLHS->value <= numRHS->value;
        }else if(compr == "!=")
        {
            boolVal->value = numLHS->value != numRHS->value;
        }else if(compr == ">")
        {
            boolVal->value = numLHS->value > numRHS->value;
        }else if(compr == "<")
        {
            boolVal->value = numLHS->value < numRHS->value;
        }

        return boolVal;
    }else if(lhs->GetType() == Values::BoolValue && rhs->GetType() == Values::BoolValue)
    {
        auto* boolLHS = static_cast<Values::BoolVal*>(lhs.get());
        auto* boolRHS = static_cast<Values::BoolVal*>(rhs.get());
        string compr = binaryCompr->compr;

        if(compr == "==")
        {
            boolVal->value = boolLHS->value == boolRHS->value;
            
            return boolVal;
        }else if(compr == "!=")
        {
            boolVal->value = boolLHS->value != boolRHS->value;
            
            return boolVal;
        }
    }else if(lhs->GetType() == Values::StringValue && rhs->GetType() == Values::StringValue)
    {
        auto* stringLHS = static_cast<Values::StringVal*>(lhs.get());
        auto* stringRHS = static_cast<Values::StringVal*>(rhs.get());
        string compr = binaryCompr->compr;

        if(compr == "==")
        {
            boolVal->value = stringLHS->value == stringRHS->value;
            
            return boolVal;
        }else if(compr == "!=")
        {
            boolVal->value = stringLHS->value != stringRHS->value;

            return boolVal;
        }

    }

    return Values::MAKE_NULL();
}

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateBinaryExpression(AST::BinaryExpression* binaryExpr, Environment* env)
{
    const unique_ptr<Values::RuntimeVal> lhs = Evaluate(binaryExpr->left.get(), env);
    const unique_ptr<Values::RuntimeVal> rhs = Evaluate(binaryExpr->right.get(), env);

    if(lhs->GetType() == Values::NumberValue && rhs->GetType() == Values::NumberValue)
    {
        auto* numLHS = static_cast<Values::NumberVal*>(lhs.get());
        auto* numRHS = static_cast<Values::NumberVal*>(rhs.get());
        string oper = binaryExpr->oper;

        return EvaluateNumericBinaryExpression(numLHS, numRHS, oper);
    }

    return Values::MAKE_NULL();
}

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateNumericBinaryExpression(Values::NumberVal* lhs, Values::NumberVal* rhs, string oper)
{
    unique_ptr<Values::NumberVal> numVal = make_unique<Values::NumberVal>();

    switch(oper[0])
    {
        case '+':
        {
            numVal->value = lhs->value + rhs->value;
            break;
        }
        case '-':
        {
            numVal->value = lhs->value - rhs->value;
            break;
        }
        case '*':
        {
            numVal->value = lhs->value * rhs->value;
            break;
        }
        case '/':
        {
            numVal->value = lhs->value / rhs->value;
            break;
        }
        case '%':
        {
            numVal->value = lhs->value % rhs->value;
            break;
        }
    }

    return numVal;
}

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateIdentifier(string varName, Environment* env)
{
    unique_ptr<Values::RuntimeVal> value = env->LookupVar(varName);

    return value;
}

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateAssignmentExpression(AST::AssignmentExpression* astNode, Environment* env)
{
    if(astNode->assigne->GetType() != AST::Ident)
    {
        cerr << "Assignment to expressions other than identifiers are not supported as of now." << endl;
        exit(0);
    }

    auto* ident = static_cast<AST::Identifier*>(astNode->assigne.get());
    auto* value = static_cast<AST::Expression*>(astNode->value.get());
    return env->AssignVar(ident->symbol, Evaluate(value, env));
}

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateCallExpression(AST::CallExpression* callExpr, Environment* env)
{
    auto args = make_unique<vector<unique_ptr<Values::RuntimeVal>>>();
    for(int i = 0; i < callExpr->args->size(); i++)
    {
        args->push_back(Evaluate(callExpr->args->at(i).get(), env));
    }

    auto expr = Evaluate(callExpr->caller.get(), env);
    if(expr->GetType() == Values::NativeFnValue)
    {
        auto* nativeFnNode = static_cast<Values::NativeFnVal*>(expr.get());
        unique_ptr<Values::RuntimeVal> result = nativeFnNode->call(move(args), env); 
        return result;
    }else if(expr->GetType() == Values::FnValue)
    {
        const auto* fnNode = static_cast<Values::FnVal*>(expr.get());
        const auto fnScope = make_unique<Environment>(fnNode->declarationEnv);
        
        for(int i = 0; i < fnNode->parameters.size(); i++)
        {
            const string varName = fnNode->parameters[i];
            fnScope->DeclareVar(varName, args->at(i)->Clone(), true);
        }

        unique_ptr<Values::RuntimeVal> result = Values::MAKE_NULL();
        for(const auto& stmt : *fnNode->body)
        {
            result = move(Evaluate(stmt.get(), fnScope.get())); 
        }

        return result;
    }
    

    cerr << "Cannot call a value that is not a function." << endl;
    exit(0);
}

unique_ptr<Values::RuntimeVal> Interpreter::EvaluateMemberExpression(AST::MemberExpression* memberExpr, Environment* env)
{
    auto value = Evaluate(memberExpr->object.get(), env);

    if(value->GetType() != Values::ObjectValue)
    {
        cerr << "Cannot access property of a non-object value" << endl;
        exit(0);
    }
    
    auto objVal = static_cast<Values::ObjectVal*>(value.get());
    auto ident = static_cast<AST::Identifier*>(memberExpr->property.get());
    
    auto it = objVal->properties->find(ident->symbol);
    
    if(it == objVal->properties->end())
    {
        cerr << "No property found with the identifier " << ident->symbol << " in the given object." << endl;
        exit(0);
    }

    return it->second->Clone();
}

unique_ptr<Values::RuntimeVal> Interpreter::Evaluate(AST::Statement* astNode, Environment* env)
{
    switch(astNode->GetType())
    {
        case AST::NumLiteral:
        {
            auto* numNode = static_cast<AST::NumericLiteral*>(astNode);
            
            unique_ptr<Values::NumberVal> numVal = Values::MAKE_NUMBER(numNode->value);
            return numVal;
        }

        case AST::StrLiteral:
        {
            auto* stringNode = static_cast<AST::StringLiteral*>(astNode);
            
            unique_ptr<Values::StringVal> stringVal = Values::MAKE_STRING(stringNode->value);
            return stringVal;
        }

        case AST::VarDeclar:
        {
            auto* varDecNode = static_cast<AST::VarDeclaration*>(astNode);
            
            return EvaluateVarDeclaration(varDecNode, env);
        }

        case AST::FnDeclar:
        {
            auto* fnDecNode = static_cast<AST::FnDeclaration*>(astNode);
            
            return EvaluateFnDeclaration(fnDecNode, env);
        }

        case AST::IfStmt:
        {
            auto* ifStmtNode = static_cast<AST::IfStatement*>(astNode);
            
            return EvaluateIfStatement(ifStmtNode, env);
        }

        case AST::ForStmt:
        {
            auto* forStmtNode = static_cast<AST::ForStatement*>(astNode);
            
            return EvaluateForStatement(forStmtNode, env);
        }

        case AST::WhileStmt:
        {
            auto* whileStmtNode = static_cast<AST::WhileStatement*>(astNode);
            
            return EvaluateWhileStatement(whileStmtNode, env);
        }

        case AST::CallExpr:
        {
            auto* callExprNode = static_cast<AST::CallExpression*>(astNode);
            
            return EvaluateCallExpression(callExprNode, env);
        }

        case AST::MemberExpr:
        {
            auto* memberExprNode = static_cast<AST::MemberExpression*>(astNode);
            
            return EvaluateMemberExpression(memberExprNode, env);
        }

        case AST::AssignmentExpr:
        {
            auto* assignmentExprNode = static_cast<AST::AssignmentExpression*>(astNode);
            
            return EvaluateAssignmentExpression(assignmentExprNode, env);
        }

        case AST::ObjLiteral:
        {
            auto* objNode = static_cast<AST::ObjectLiteral*>(astNode);
            
            return EvaluateObjectExpression(objNode, env);
        }
        
        case AST::Ident:
        {
            auto* identNode = static_cast<AST::Identifier*>(astNode);
            return EvaluateIdentifier(identNode->symbol, env);
        }

        case AST::BinaryExpr:
        {
            auto* binaryNode = static_cast<AST::BinaryExpression*>(astNode);
            return EvaluateBinaryExpression(binaryNode, env);
        }

        case AST::BinaryCompr:
        {
            auto* binaryNode = static_cast<AST::BinaryComparison*>(astNode);
            return EvaluateBinaryComparison(binaryNode, env);
        }

        case AST::Progr:
        {
            auto* programNode = static_cast<AST::Program*>(astNode);
            return EvaluateProgram(programNode, env);
        }

        default:
            cerr << "This AST Node has not yet been setup for interpretation.";
            exit(0); 
    }
}