#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <memory>

#include "AST.hpp"
#include "Parser.hpp"

int main()
{
    Parser parser;
    std::ifstream file("code/main.dn");


    if (!file.is_open()) {
        std::cerr << "Error: Could not open file.\n";
        return 1;
    }
    
    std::ostringstream buffer;
    buffer << file.rdbuf();
    
    std::string sorceCode = buffer.str();
    std::unique_ptr<AST::Program> test = parser.ProduceAST(sorceCode);

    AST::Debug(*test);

    return 0;
}