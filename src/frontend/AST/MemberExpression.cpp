#include "frontend/AST.hpp"

// Clone definiton for member expression node
unique_ptr<AST::Statement> AST::MemberExpression::Clone() 
{ 
    auto memberExpr = make_unique<MemberExpression>();

    // assign oper from current node to clone MemberExpression node
    memberExpr->computed = computed;

    // clone and assign the assigne and value from the current node to
    // the clone MemberComparison node
    memberExpr->object.reset(static_cast<Expression*>(object->Clone().release()));
    memberExpr->property.reset(static_cast<Expression*>(property->Clone().release()));
            
    return memberExpr;
}