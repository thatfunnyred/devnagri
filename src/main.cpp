#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <memory>

#include "frontend/AST.hpp"
#include "runtime/Values.hpp"
#include "frontend/Parser.hpp"
#include "runtime/Interpreter.hpp"
#include "utils/Logger.hpp"

int main()
{
    Parser parser;
    auto env = make_unique<Environment>();

    Logger::Log(Logger::INFO, "Exploring the files...");
    
    Interpreter interpreter;
    ifstream file("code/main.dn");
    
    if (!file.is_open()) {
        cerr << "Error: Could not open file.\n";
        return 1;
    }

    Logger::Log(Logger::INFO, "Opened source code, trying to parse it.");
    
    ostringstream buffer;
    buffer << file.rdbuf();
    
    string sorceCode = buffer.str();
    unique_ptr<AST::Program> test = parser.ProduceAST(sorceCode);

    Logger::Log(Logger::INFO, "Parsed the source code into an AST.");
    
    // AST::Debug(*test);
    
    interpreter.Evaluate(test.get(), env.get());
    
    Logger::Log(Logger::INFO, "Code executed successfully.");

    return 0;
}