#include "frontend/AST.hpp"

// Clone definiton for while statement node
unique_ptr<AST::Statement> AST::WhileStatement::Clone() {
    auto whileStmt = make_unique<WhileStatement>();
    
    // clone, release and assign the stmt from the current node to the clone WhileStatement
    whileStmt->stmt.reset(static_cast<Expression*>(stmt->Clone().release()));
    
    // check if the body from the current node is empty,
    // return the clone forStmt 
    if(body.size() == 0) return whileStmt;
       
    // loop through the statements from body
    for(const auto& bodyStmt : body)
    {
        // clone and assign the statement to the body in the clone WhileStatement
        whileStmt->body.push_back(bodyStmt->Clone());
    }

    return whileStmt;
}