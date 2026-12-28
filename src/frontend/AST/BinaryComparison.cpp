#include "frontend/AST.hpp"

// Clone definiton for binary expression node
unique_ptr<AST::Statement> AST::BinaryComparison::Clone() 
{ 
    auto binaryCompr = make_unique<BinaryComparison>();

    // assign compr from current node to clone BinaryComparison node
    binaryCompr->compr = compr;

    // clone and assign the assigne and value from the current node to
    // the clone BinaryComparison node
    binaryCompr->left.reset(static_cast<Expression*>(left->Clone().release()));    
    binaryCompr->right.reset(static_cast<Expression*>(right->Clone().release()));            
    
    return binaryCompr;
}