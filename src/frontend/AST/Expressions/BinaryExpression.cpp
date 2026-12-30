#include "frontend/AST.hpp"

// Clone definiton for binary expression node
unique_ptr<AST::Statement> AST::BinaryExpression::Clone() 
{ 
    auto binaryExpr = make_unique<BinaryExpression>();
    
    // assign oper from current node to clone BinaryExpression node
    binaryExpr->oper = oper;

    // clone and assign the assigne and value from the current node to
    // the clone BinaryExpression node
    binaryExpr->left.reset(static_cast<Expression*>(left->Clone().release()));
    binaryExpr->right.reset(static_cast<Expression*>(right->Clone().release()));
            
    return binaryExpr;
}