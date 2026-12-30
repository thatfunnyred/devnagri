#include "frontend/AST.hpp"

// Clone definiton for property node
unique_ptr<AST::Statement> AST::Property::Clone()
{ 
    auto prop = make_unique<Property>();

    // assign key from current node to clone Property node
    prop->key = key;

    // check if the value from the current node is a null pointer,
    // return the clone prop
    if(value == nullptr) return prop;

    // clone and assign the assigne and value from the current node to
    // the clone Property node
    prop->value.reset(static_cast<Expression*>(value->Clone().release()));
    
    return prop;
}