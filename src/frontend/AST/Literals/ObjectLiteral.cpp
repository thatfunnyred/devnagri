#include "frontend/AST.hpp"

// Clone definiton for object literal node
unique_ptr<AST::Statement> AST::ObjectLiteral::Clone()
{ 
    auto objLiteral = make_unique<ObjectLiteral>();
    
    // loop through the properties in properties
    for(const auto& prop : properties)
    {
        // clone and release the property, then cast it to property (clone returns a statement type),
        // and push it to properties of clone ObjectLiteral
        objLiteral->properties.push_back(unique_ptr<Property>(static_cast<Property*>(prop->Clone().release())));
    }

    return objLiteral;
}