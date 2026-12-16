#include <iostream>
#include "frontend/AST.hpp"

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

        case VarDeclar:
        {
            const auto& var = static_cast<const VarDeclaration&>(node);

            std::cout << indent << "Var Declaration: " << '\n';

            std::string indent((depth + 1) * 4, ' ');
            
            std::cout << indent << "Identifier: " << var.identifier << '\n';
            std::cout << indent << "Value: " << '\n';

            Debug(*var.value.value(), depth + 2);

            break;
        }

        case AssignmentExpr:
        {
            const auto& var = static_cast<const AssignmentExpression&>(node);

            std::cout << indent << "Assignment Expression: " << '\n';

            std::string indent((depth + 1) * 4, ' ');
            
            
            if(var.assigne)
            {
                std::cout << indent << "Assigne: " << '\n';
                Debug(*var.assigne, depth + 2);
            }
            
            if(var.value)
            {
                std::cout << indent << "Value: " << '\n';
                Debug(*var.value, depth + 2);
            }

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