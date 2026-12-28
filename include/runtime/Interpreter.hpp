#pragma once 
#include "runtime/Values.hpp"
#include "runtime/Environment.hpp"

#include "frontend/AST.hpp"
#include <memory>

using namespace std;

class Interpreter {
    private:
        unique_ptr<Values::RuntimeVal> EvaluateProgram(AST::Program* program, Environment* env);
        unique_ptr<Values::RuntimeVal> EvaluateBinaryExpression(AST::BinaryExpression* binaryExpr, Environment* env);
        unique_ptr<Values::RuntimeVal> EvaluateBinaryComparison(AST::BinaryComparison* binaryCompr, Environment* env);
        unique_ptr<Values::RuntimeVal> EvaluateAssignmentExpression(AST::AssignmentExpression* assignExpr, Environment* env);
        unique_ptr<Values::RuntimeVal> EvaluateObjectExpression(AST::ObjectLiteral* assignExpr, Environment* env);
        unique_ptr<Values::RuntimeVal> EvaluateIdentifier(string varName, Environment* env);
        unique_ptr<Values::RuntimeVal> EvaluateVarDeclaration(AST::VarDeclaration* varDec, Environment* env);
        unique_ptr<Values::RuntimeVal> EvaluateIfStatement(AST::IfStatement* ifStmt, Environment* env);
        unique_ptr<Values::RuntimeVal> EvaluateForStatement(AST::ForStatement* forStmt, Environment* env);
        unique_ptr<Values::RuntimeVal> EvaluateWhileStatement(AST::WhileStatement* whileStmt, Environment* env);
        unique_ptr<Values::RuntimeVal> EvaluateFnDeclaration(AST::FnDeclaration* fnDec, Environment* env);
        unique_ptr<Values::RuntimeVal> EvaluateCallExpression(AST::CallExpression* callExpr, Environment* env);
        unique_ptr<Values::RuntimeVal> EvaluateMemberExpression(AST::MemberExpression* callExpr, Environment* env);
        unique_ptr<Values::RuntimeVal> EvaluateNumericBinaryExpression(Values::NumberVal* lhs, Values::NumberVal* rhs, string oper);

    public:
        unique_ptr<Values::RuntimeVal> Evaluate(AST::Statement* astNode, Environment* env);
};