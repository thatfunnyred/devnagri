#include <iostream>
#include "AST.hpp"

void AST::Debug(Statement& node, int depth)
{
    std::string indent(depth * 4, ' ');

    switch(node.GetType())
    {
        case Progr:
        {
            const auto& program = static_cast<const Program&>(node);

            std::cout << indent << "Program\n";

            for(const auto& statement : program.body)
            {
                Debug(*statement, depth + 1);
            }

            break;
        }

        case NumLiteral:
        {
            const auto& num = static_cast<const NumericLiteral&>(node);

            std::cout << indent << "NumericLiteral: " << num.value << '\n';

            break;
        }

        case Ident:
        {
            const auto& identifier = static_cast<const Identifier&>(node);

            std::cout << indent << "Identifier: " << identifier.symbol << '\n';

            break;
        }

        case BinaryExpr:
        {
            const auto& binary = static_cast<const BinaryExpression&>(node);

            std::cout << indent << "BinaryExpression: " << binary.oper << '\n';

            if(binary.left)
            {
                Debug(*binary.left, depth + 1);
            }

            if(binary.right)
            {
                Debug(*binary.right, depth + 1);
            }

            break;
        }
    }
}