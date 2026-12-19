#pragma once
#include <vector>
#include <string>
#include <memory>
#include <optional>

class AST
{
    public:
        enum NodeType {
            Progr,
            NumLiteral,
            Ident,
            BinaryExpr,
            AssignmentExpr,
            VarDeclar,
            ObjLiteral,
            Prop
        };

        struct Statement {
            virtual NodeType GetType() = 0;
            virtual ~Statement() = default;
        };

        struct Program : Statement {
            NodeType GetType() override { return Progr; }
            
            std::vector<std::unique_ptr<Statement>> body;
        };
        
        struct Expression : Statement {};
        
        struct VarDeclaration : Statement {
            NodeType GetType() override { return VarDeclar; }
            
            bool isConstant;
            std::string identifier;
            std::optional<std::unique_ptr<Expression>> value;
        };
        
        struct NumericLiteral : Expression {
            NodeType GetType() override { return NumLiteral; }
            int value = 0;
        };

        struct AssignmentExpression : Expression {
            NodeType GetType() override { return AssignmentExpr; }
            std::unique_ptr<Expression> assigne; 
            std::unique_ptr<Expression> value; 
        };

        struct Identifier : Expression {
            NodeType GetType() override { return Ident; }
            std::string symbol;
        };

        struct BinaryExpression : Expression {
            NodeType GetType() override { return BinaryExpr; }

            std::unique_ptr<Expression> left;
            std::unique_ptr<Expression> right;
            std::string oper;
        };
        
        struct Property : Expression {
            NodeType GetType() override { return Prop; }
            std::string key; 
            std::optional<std::unique_ptr<Expression>> value; 
        };

        struct ObjectLiteral : Expression {
            NodeType GetType() override { return ObjLiteral; }
            std::unique_ptr<std::vector<std::unique_ptr<Property>>> properties;
        };

        static void Debug(Statement& node, int depth = 0);
};