#pragma once
#include <vector>
#include <string>
#include <memory>

class AST
{
    public:
        enum NodeType {
            Progr,
            NumLiteral,
            Ident,
            BinaryExpr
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

        struct NumericLiteral : Expression {
            NodeType GetType() override { return NumLiteral; }
            int value = 0;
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

        static void Debug(Statement& node, int depth = 0);
};