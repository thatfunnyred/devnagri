#include "frontend/AST.hpp"

// Clone definiton for variable declaration node
unique_ptr<AST::Statement> AST::VarDeclaration::Clone() 
{
    auto varDec = make_unique<VarDeclaration>();

    // copy the data from current node to the clone VarDeclaration node
    varDec->isConstant = isConstant;
    varDec->identifier = identifier;

    // return the node if the value is empty
    if(value == nullptr) return varDec;
    
    // clone the value, release the ownership, convert it into an expression as Clone() returns Statement, 
    // then assign the value to clone VarDeclaration
    varDec->value.reset(static_cast<Expression*>(value->Clone().release()));

    return varDec;
}