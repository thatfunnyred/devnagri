#include "frontend/AST.hpp"

// Clone definiton for call expression node
unique_ptr<AST::Statement> AST::CallExpression::Clone() 
{ 
    auto callExpr = make_unique<CallExpression>();

    // clone and assign the assigne and value from the current node to
    // the clone MemberComparison node
    callExpr->caller.reset(static_cast<Expression*>(caller->Clone().release()));

    // check if the body from the current node is empty,
    // return the clone callExpr 
    if(args.size() == 0) return callExpr;
    
    // loop through Expression present in args 
    for(const auto& arg : args)
    {
        // clone and release the arg to be casted as expression and pushed back to clone CallExpression
        callExpr->args.push_back(unique_ptr<Expression>(static_cast<Expression*>(arg->Clone().release())));
    }

    return callExpr;
}