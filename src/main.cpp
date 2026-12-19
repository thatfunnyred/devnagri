#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <memory>

#include "frontend/AST.hpp"
#include "runtime/Values.hpp"
#include "frontend/Parser.hpp"
#include "runtime/Interpreter.hpp"
#include <memory>

void DebugObject(const Values::ObjectVal* obj, int indent = 0)
{
    if (!obj || !obj->properties) {
        std::cout << "null";
        return;
    }

    std::string padding(indent, ' ');

    std::cout << "{\n";

    for (const auto& [key, value] : *obj->properties)
    {
        std::cout << padding << "  \"" << key << "\": ";

        switch (value->GetType())
        {
            case Values::NullValue:
                std::cout << "null";
                break;

            case Values::NumberValue:
            {
                auto* num = static_cast<Values::NumberVal*>(value.get());
                std::cout << num->value;
                break;
            }

            case Values::BoolValue:
            {
                auto* boolean = static_cast<Values::BoolVal*>(value.get());
                std::cout << (boolean->value ? "true" : "false");
                break;
            }

            case Values::ObjectValue:
            {
                auto* nested = static_cast<Values::ObjectVal*>(value.get());
                DebugObject(nested, indent + 2);
                break;
            }
        }

        std::cout << '\n';
    }

    std::cout << padding << "}";
}

int main()
{
    Parser parser;
    std::unique_ptr<Environment> env = std::make_unique<Environment>();
    Interpreter interpreter;
    std::ifstream file("code/main.dn");

    env->DeclareVar("NULL", Values::MAKE_NULL(), true);
    env->DeclareVar("TRUE", Values::MAKE_BOOL(true), true);
    env->DeclareVar("FALSE", Values::MAKE_BOOL(false), true);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file.\n";
        return 1;
    }
    
    std::ostringstream buffer;
    buffer << file.rdbuf();
    
    std::string sorceCode = buffer.str();
    std::unique_ptr<AST::Program> test = parser.ProduceAST(sorceCode);

    AST::Debug(*test);

    std::unique_ptr<Values::RuntimeVal> value = interpreter.Evaluate(test.get(), env.get());
    if(value->GetType() == Values::NumberValue)
    {
        auto* numVal = static_cast<Values::NumberVal*>(value.get());
        std::cout << numVal->value << std::endl;
    }else if(value->GetType() == Values::NullValue)
    {
        std::cout << "null" << std::endl;
    }else if(value->GetType() == Values::BoolValue)
    {
        std::cout << "bool" << std::endl;
    }else if(value->GetType() == Values::ObjectValue)
    {
        auto* objVal = static_cast<Values::ObjectVal*>(value.get());
        DebugObject(objVal);
    }

    return 0;
}