#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <memory>

#include "AST.hpp"
#include "Values.hpp"
#include "Parser.hpp"
#include "Interpreter.hpp"
#include <memory>

int main()
{
    Parser parser;
    std::unique_ptr<Environment> env = std::make_unique<Environment>();
    Interpreter interpreter;
    std::ifstream file("code/main.dn");

    env->DeclareVar("X", Values::MAKE_NUMBER(100));
    env->DeclareVar("Y", Values::MAKE_NUMBER(200));
    env->DeclareVar("NULL", Values::MAKE_NULL());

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
    }

    return 0;
}