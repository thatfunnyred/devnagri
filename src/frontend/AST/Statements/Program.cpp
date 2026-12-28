#include "frontend/AST.hpp"

// Clone definiton for program node
unique_ptr<AST::Statement> AST::Program::Clone()
{
    auto program = make_unique<Program>();
    
    // check if any statements exists in body, if doesn't then return the empty program node. 
    if(body.size() == 0) return program;

    // loop through the statements stored inside body
    for(const auto& stmt : body)
    {
        // clone and to push the statement to the clone Program node
        program->body.push_back(stmt->Clone());
    }

    return program;
}