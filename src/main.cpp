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
        cout << "null";
        return;
    }

    string padding(indent, ' ');

    cout << "{\n";

    for (const auto& [key, value] : *obj->properties)
    {
        cout << padding << "  \"" << key << "\": ";

        switch (value->GetType())
        {
            case Values::NullValue:
                cout << "null";
                break;

            case Values::NumberValue:
            {
                auto* num = static_cast<Values::NumberVal*>(value.get());
                cout << num->value;
                break;
            }

            case Values::BoolValue:
            {
                auto* boolean = static_cast<Values::BoolVal*>(value.get());
                cout << (boolean->value ? "true" : "false");
                break;
            }

            case Values::ObjectValue:
            {
                auto* nested = static_cast<Values::ObjectVal*>(value.get());
                DebugObject(nested, indent + 2);
                break;
            }
        }

        cout << '\n';
    }

    cout << padding << "}";
}

int main()
{
    Parser parser;
    unique_ptr<Environment> env = make_unique<Environment>();
    Interpreter interpreter;
    ifstream file("code/main.dn");

    if (!file.is_open()) {
        cerr << "Error: Could not open file.\n";
        return 1;
    }
    
    ostringstream buffer;
    buffer << file.rdbuf();
    
    string sorceCode = buffer.str();
    unique_ptr<AST::Program> test = parser.ProduceAST(sorceCode);

    AST::Debug(*test);

    unique_ptr<Values::RuntimeVal> value = interpreter.Evaluate(test.get(), env.get());

    return 0;
}