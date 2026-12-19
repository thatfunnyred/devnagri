#pragma once 
#include "runtime/Values.hpp"
#include "runtime/Environment.hpp"

#include "frontend/AST.hpp"
#include <memory>

class Interpreter {
    private:
        std::unique_ptr<Values::RuntimeVal> EvaluateProgram(AST::Program* program, Environment* env);
        std::unique_ptr<Values::RuntimeVal> EvaluateBinaryExpression(AST::BinaryExpression* binaryExpr, Environment* env);
        std::unique_ptr<Values::RuntimeVal> EvaluateAssignmentExpression(AST::AssignmentExpression* assignExpr, Environment* env);
        std::unique_ptr<Values::RuntimeVal> EvaluateObjectExpression(AST::ObjectLiteral* assignExpr, Environment* env);
        std::unique_ptr<Values::RuntimeVal> EvaluateIdentifier(string varName, Environment* env);
        std::unique_ptr<Values::RuntimeVal> EvaluateVarDeclaration(AST::VarDeclaration* varDec, Environment* env);
        std::unique_ptr<Values::RuntimeVal> EvaluateNumericBinaryExpression(Values::NumberVal* lhs, Values::NumberVal* rhs, std::string oper);

    public:
        std::unique_ptr<Values::RuntimeVal> Evaluate(AST::Statement* astNode, Environment* env);
};