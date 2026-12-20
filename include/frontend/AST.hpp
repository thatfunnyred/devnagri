#pragma once
#include <vector>
#include <string>
#include <memory>
#include <optional>

using namespace std;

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
            MemberExpr,
            CallExpr,
            ObjLiteral,
            Prop
        };

        struct Statement {
            virtual NodeType GetType() = 0;
            virtual ~Statement() = default;
        };

        struct Program : Statement {
            NodeType GetType() override { return Progr; }
            
            vector<unique_ptr<Statement>> body;
        };
        
        struct Expression : Statement {};
        
        struct VarDeclaration : Statement {
            NodeType GetType() override { return VarDeclar; }
            
            bool isConstant;
            string identifier;
            optional<unique_ptr<Expression>> value;
        };
        
        struct NumericLiteral : Expression {
            NodeType GetType() override { return NumLiteral; }
            int value = 0;
        };

        struct AssignmentExpression : Expression {
            NodeType GetType() override { return AssignmentExpr; }
            unique_ptr<Expression> assigne; 
            unique_ptr<Expression> value; 
        };

        struct Identifier : Expression {
            NodeType GetType() override { return Ident; }
            string symbol;
        };

        struct BinaryExpression : Expression {
            NodeType GetType() override { return BinaryExpr; }

            unique_ptr<Expression> left;
            unique_ptr<Expression> right;
            string oper;
        };

        struct CallExpression : Expression {
            NodeType GetType() override { return CallExpr; }

            unique_ptr<Expression> caller;
            unique_ptr<vector<unique_ptr<Expression>>> args;
        };

        struct MemberExpression : Expression {
            NodeType GetType() override { return MemberExpr; }

            unique_ptr<Expression> object;
            unique_ptr<Expression> property;
            bool computed;
        };
        
        struct Property : Expression {
            NodeType GetType() override { return Prop; }
            string key; 
            optional<unique_ptr<Expression>> value; 
        };

        struct ObjectLiteral : Expression {
            NodeType GetType() override { return ObjLiteral; }
            unique_ptr<vector<unique_ptr<Property>>> properties;
        };

        static void Debug(Statement& node, int depth = 0);
};