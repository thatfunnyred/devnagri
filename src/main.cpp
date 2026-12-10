#include <iostream>
#include "Lexer.hpp"

int main()
{
    Lexer lexer;

    std::vector<Lexer::TOKEN> test = lexer.Tokenize("4 + 1");

    for(int i = 0; i < test.size(); i++)
    {
        std::cout << test[i].value << std::endl;
        
        if(test[i].tokenType == Lexer::Number)
        {
            std::cout << "Number" << std::endl;
        }else if(test[i].tokenType == Lexer::BinaryOperator){
            std::cout << "Binary Operator" << std::endl;
        }
    }

    return 0;
}