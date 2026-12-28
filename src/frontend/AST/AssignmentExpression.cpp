#include "frontend/AST.hpp"

// Clone definiton for assignment expression node
unique_ptr<AST::Statement> AST::AssignmentExpression::Clone() 
{ 
    auto assignExpr = make_unique<AssignmentExpression>();

    // clone and assign the assigne and value from the current node to
    // the clone AssignmentExpression node
    assignExpr->assigne.reset(static_cast<Expression*>(assigne->Clone().release()));
    assignExpr->value.reset(static_cast<Expression*>(value->Clone().release()));

    return assignExpr;
}   