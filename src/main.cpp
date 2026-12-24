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

int main()
{
    Parser parser;
    auto env = make_unique<Environment>();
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

    // AST::Debug(*test);

    unique_ptr<Values::RuntimeVal> value = interpreter.Evaluate(test.get(), env.get());

    return 0;
}