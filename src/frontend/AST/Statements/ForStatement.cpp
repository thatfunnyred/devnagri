#include "frontend/AST.hpp"

// Clone definiton for for statement node
unique_ptr<AST::Statement> AST::ForStatement::Clone() 
{
    auto forStmt = make_unique<ForStatement>();
                
    // assign degined from  current node to the clone ForStatement node
    forStmt->defined = defined;

    // clone and reset the ownership of the data from current node to the clone ForStatement node
    forStmt->identifier.reset(static_cast<Expression*>(identifier->Clone().release()));
    forStmt->iterator.reset(static_cast<Expression*>(iterator->Clone().release()));

    // check if the body from the current node is empty,
    // return the clone forStmt 
    if(body.size() == 0) return forStmt;

    // loop through the statements from body
    for(const auto& stmt : body)
    {
        // clone and assign the statement to the body in the clone ForStatement
        forStmt->body.push_back(stmt->Clone());
    }

    return forStmt;
}