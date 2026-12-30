#include "frontend/AST.hpp"

// Clone definiton for if statement node
unique_ptr<AST::Statement> AST::IfStatement::Clone() 
{
    auto ifStmt = make_unique<IfStatement>();
    
    // clone and assign the statement from the current if statement to 
    // the clone if statement
    ifStmt->expr.reset(static_cast<Expression*>(expr->Clone().release()));
    
    // assign bodyTRUE only if there are elements inside of the body
    if(bodyTRUE.size() > 0)
    {
        // loop statements contained by the bodyTRUE
        for(const auto& stmt : bodyTRUE)
        {
            // clone and push the statement to the bodyTRUE of the clone if statement
            ifStmt->bodyTRUE.push_back(stmt->Clone());
        }
    }

    // assign bodyFALSE only if there are elements inside of the body
    if(bodyFALSE.size() > 0)
    {
        // loop statements contained by the bodyFALSE
        for(const auto& stmt : bodyFALSE)
        {
            // clone and push the statement to the bodyFALSE of the clone if statement
            ifStmt->bodyFALSE.push_back(stmt->Clone());
        }
    }
    
    return ifStmt;
}