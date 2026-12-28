// #include <iostream>
// #include "frontend/AST.hpp"

// void AST::Debug(Statement& node, int depth)
// {
//     string indent(depth * 4, ' ');

//     switch(node.GetType())
//     {
//         case Progr:
//         {
//             const auto& program = static_cast<const Program&>(node);

//             cout << indent << "Program\n";

//             for(const auto& statement : program.body)
//             {
//                 Debug(*statement, depth + 1);
//             }

//             break;
//         }

//         case NumLiteral:
//         {
//             const auto& num = static_cast<const NumericLiteral&>(node);

//             cout << indent << "NumericLiteral: " << num.value << '\n';

//             break;
//         }

//         case FnDeclar:
//         {
//             const auto& fnDec = static_cast<const FnDeclaration&>(node);

//             cout << indent << "FunctionDeclaration: " << '\n';

//             string indent((depth + 1) * 4, ' ');
            
//             cout << indent << "Name: " << fnDec.name << '\n';
            
//             cout << indent << "Parameters: " << '\n';

//             for(const string& param : fnDec.parameters)
//             {
//                 cout << indent + "    " << "Param: " << param << '\n';
//             }

//             cout << indent << "Body: " << '\n';

//             for(const auto& statement : *fnDec.body)
//             {
//                 Debug(*statement, depth + 2);
//             }

//             break;
//         }

//         case CallExpr:
//         {
//             const auto& callExpr = static_cast<const CallExpression&>(node);

//             cout << indent << "CallExpression: " << '\n';

//             string indent((depth + 1) * 4, ' ');
            
//             cout << indent << "Caller: " << '\n';
            
//             Debug(*callExpr.caller, depth + 2);
            
//             cout << indent << "Arguements: " << '\n';

//             for(int i = 0; i < callExpr.args->size(); i++)
//             {
//                 Debug(*(*callExpr.args)[i], depth + 2);
//             }

//             break;
//         }

//         case MemberExpr:
//         {
//             const auto& memberExpr = static_cast<const MemberExpression&>(node);

//             cout << indent << "MemberExpression: " << '\n';

//             string indent((depth + 1) * 4, ' ');
            
//             cout << indent << "Object: " << '\n';

//             Debug(*memberExpr.object, depth + 2);
            
//             cout << indent << "Property: " << '\n';

//             Debug(*memberExpr.property, depth + 2);

//             break;
//         }

//         case VarDeclar:
//         {
//             const auto& var = static_cast<const VarDeclaration&>(node);

//             cout << indent << "Var Declaration: " << '\n';

//             string indent((depth + 1) * 4, ' ');
            
//             cout << indent << "Identifier: " << var.identifier << '\n';
//             cout << indent << "Value: " << '\n';

//             if(var.value.has_value())
//             {
//                 Debug(*var.value.value(), depth + 2);
//             }else{
//                 string indent((depth + 1) * 4, ' ');
//                 cout << indent << "NULL" << '\n';
//             }

//             break;
//         }

//         case AssignmentExpr:
//         {
//             const auto& var = static_cast<const AssignmentExpression&>(node);

//             cout << indent << "Assignment Expression: " << '\n';

//             string indent((depth + 1) * 4, ' ');
            
            
//             if(var.assigne)
//             {
//                 cout << indent << "Assigne: " << '\n';
//                 Debug(*var.assigne, depth + 2);
//             }
            
//             if(var.value)
//             {
//                 cout << indent << "Value: " << '\n';
//                 Debug(*var.value, depth + 2);
//             }

//             break;
//         }

//         case ObjLiteral:
//         {
//             const auto& obj = static_cast<const ObjectLiteral&>(node);

//             cout << indent << "Object Literal: " << '\n';

//             string indent((depth + 1) * 4, ' ');
            
//             for(int i = 0; i < obj.properties->size(); i++)
//             {
//                 Debug(*(*obj.properties)[i], depth + 1);
//             }

//             break;
//         }

//         case Prop:
//         {
//             const auto& prop = static_cast<const Property&>(node);

//             cout << indent << "Property: " << '\n';
            
//             string indent((depth + 1) * 4, ' ');
            
//             cout << indent << "Key: " << prop.key << '\n';
//             cout << indent << "Value: " << '\n';

//             if(prop.value.has_value())
//             {
//                 Debug(*prop.value.value(), depth + 2);
//             }

//             break;
//         }

//         case Ident:
//         {
//             const auto& identifier = static_cast<const Identifier&>(node);

//             cout << indent << "Identifier: " << identifier.symbol << '\n';

//             break;
//         }

//         case BinaryExpr:
//         {
//             const auto& binary = static_cast<const BinaryExpression&>(node);

//             cout << indent << "BinaryExpression: " << binary.oper << '\n';

//             if(binary.left)
//             {
//                 Debug(*binary.left, depth + 1);
//             }

//             if(binary.right)
//             {
//                 Debug(*binary.right, depth + 1);
//             }

//             break;
//         }

//         case BinaryCompr:
//         {
//             const auto& binary = static_cast<const BinaryComparison&>(node);

//             cout << indent << "BinaryComparison: " << binary.compr << '\n';

//             if(binary.left)
//             {
//                 Debug(*binary.left, depth + 1);
//             }

//             if(binary.right)
//             {
//                 Debug(*binary.right, depth + 1);
//             }

//             break;
//         }
//     }
// }