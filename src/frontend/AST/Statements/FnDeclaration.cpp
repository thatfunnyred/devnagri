#include "frontend/AST.hpp"

// Clone definiton for function declaration node
unique_ptr<AST::Statement> AST::FnDeclaration::Clone() 
{
    auto fnDec = make_unique<FnDeclaration>();

    // copy the data from current node to the clone FnDeclaration node
    fnDec->name = name;
    fnDec->parameters = parameters;

    // clone the body of the current FnDeclaration, and move it to the clone FnDeclaration
    fnDec->body = move(CloneBody());

    return fnDec;
}

// BodyClone definiton for function declaration  node
vector<unique_ptr<AST::Statement>> AST::FnDeclaration::CloneBody() 
{
    vector<unique_ptr<Statement>> clonedBody;
    
    // loop through the statements inside of the body
    for(const auto& statement : body)
    {
        // clone and push the statement into the clone body
        clonedBody.push_back(statement->Clone());
    }
    
    return clonedBody;
}