#pragma once
#include <vector>
#include <string>
#include <memory>
#include <optional>

using namespace std;

class AST
{
    public:

        // Types of AST nodes used in the language
        enum NodeType {
            // STATEMENTS
            Progr,
            VarDeclar,
            FnDeclar,
            IfStmt,
            ForStmt,
            WhileStmt,

            // EXPRESSIONS
            Ident,
            AssignmentExpr,
            BinaryExpr,
            BinaryCompr,
            MemberExpr,
            CallExpr,
            Prop,

            // LITERALS
            NumLiteral,
            StrLiteral,

            // MISCELLANEOUS
            ObjLiteral
        };

        // Statement, parent of all nodes, contains set default functions to be overriden by the children.
        struct Statement {
            virtual NodeType GetType() = 0;
            virtual unique_ptr<Statement> Clone() = 0;

            virtual ~Statement() = default;
        };

        // Program, contains the entire code base of a file, only one of these exist in each file.
        // contains statements to be run
        struct Program : Statement {
            // GetType() -> returns Progr as the type
            NodeType GetType() override { return Progr; }
            
            // data stored in the node
            vector<unique_ptr<Statement>> body;

            // Clones the node
            unique_ptr<Statement> Clone() override;
        };
        
        // Expression, parent to the nodes that are expressions such as assignment, comparison, etc.
        struct Expression : Statement { };
        
        // VarDeclaration, variable declaration, contains values such as "isConstant" (Tells if the variable can be redefined),
        // "identifier" (contains the symbol), "value" (contains the actual value for the variable can be empty)
        struct VarDeclaration : Statement {
            NodeType GetType() override { return VarDeclar; }
            
            // data stored in the node
            bool isConstant;
            string identifier;
            unique_ptr<Expression> value;
            
            // Clones the node
            unique_ptr<Statement> Clone() override;
        };
        
        // FnDeclaration, node to declare a function, contains "name" (identifier for the function), 
        // "parameters" (data the function requires to be executed), "body" (statements that make up the function)
        struct FnDeclaration : Statement {
            NodeType GetType() override { return FnDeclar; }
            
            // data stored in the node
            string name;
            vector<string> parameters;
            vector<unique_ptr<Statement>> body;
            
            // Clones the body of the node
            vector<unique_ptr<Statement>> CloneBody();

            // Clones the node
            unique_ptr<Statement> Clone() override;
        };
        
        // IfStatement, node for if statement, contains "stmt" (statement for the boolean value check of the if statement), 
        // "bodyTRUE" (statements for the true case), "bodyFALSE" (statements for the false case)
        struct IfStatement : Statement {
            NodeType GetType() override { return IfStmt; }
            
            // data stored in the node
            unique_ptr<Expression> expr;
            vector<unique_ptr<Statement>> bodyTRUE;
            vector<unique_ptr<Statement>> bodyFALSE;

            // clones the node
            unique_ptr<Statement> Clone() override;
        };
        
        // ForStatement, node for for statement, contains "defined" (if the given variable is already defined), 
        // "identifier" (symbol of the variable for the definition), "iterator" (the expression through which we have to iterate through),
        // "body" (statements that make up the for function)
        struct ForStatement : Statement {
            NodeType GetType() override { return ForStmt; }
            
            // data stored in the node
            bool defined;
            unique_ptr<Expression> identifier;
            unique_ptr<Expression> iterator;
            vector<unique_ptr<Statement>> body;
            
            // clones the node
            unique_ptr<Statement> Clone() override;
        };
        
        // WhileStatement, node for while statement, contains "stmt" (the boolean value check for while statement),
        // "body" (statements inside of the while statement)
        struct WhileStatement : Statement {
            NodeType GetType() override { return WhileStmt; }
            
            // data stored in the node
            unique_ptr<Expression> expr;
            vector<unique_ptr<Statement>> body;

            // clones the node
            unique_ptr<Statement> Clone() override;
        };

        // Identifier, node for identifier, contains "symbol" (symbol for the variable or name of the function)
        struct Identifier : Expression {
            NodeType GetType() override { return Ident; }

            // data stored in the node
            string symbol;

            // clones the node
            unique_ptr<Statement> Clone() override { return make_unique<Identifier>(*this); }
        };
        
        // AssignmentExpression, node for the assignment expression, contains "assigne" (the expression, to be assigned),
        // "value" (the value the assigne will be assigned)
        struct AssignmentExpression : Expression {
            NodeType GetType() override { return AssignmentExpr; }
            
            // data stored in the node
            unique_ptr<Expression> assigne; 
            unique_ptr<Expression> value;

            // clones the node
            unique_ptr<Statement> Clone() override;
        };

        // BinaryExpression, node for the binary expression, contains "left" (the left side expression to be equated),
        // "right" (the right side expression to be equated), "oper" (the operator, defines what operation to be run on the two expressions)
        struct BinaryExpression : Expression {
            NodeType GetType() override { return BinaryExpr; }
            
            // date stored in the node
            unique_ptr<Expression> left;
            unique_ptr<Expression> right;
            string oper;

            // clones the node
            unique_ptr<Statement> Clone() override;
        };

        // BinaryComparison, node for binary comparison, contains "left" (the left side expression to be compared),
        // "right" (the right side expression to be compared), "compr" (the comparison value, defines what comparison method is used)
        struct BinaryComparison : Expression {
            NodeType GetType() override { return BinaryCompr; }
            
            // data the node contains
            unique_ptr<Expression> left;
            unique_ptr<Expression> right;
            string compr;

            // clones the node
            unique_ptr<Statement> Clone() override;
        };

        // MemberExpression, node for member expression (foo.bar), contains "object" (the left side of the 'dot'),
        // "property" (right side of the 'dot', the property of the object)
        struct MemberExpression : Expression {
            NodeType GetType() override { return MemberExpr; }

            // data the node contains
            unique_ptr<Expression> object;
            unique_ptr<Expression> property;
            bool computed;

            // clones the node
            unique_ptr<Statement> Clone() override;
        };

        // CallExpression, node for call expression (foo()), contains "caller" (the function to be called),
        // "args" (the arguements passed to the function, when it is called)
        struct CallExpression : Expression {
            NodeType GetType() override { return CallExpr; }
            
            // data the node contains
            unique_ptr<Expression> caller;
            vector<unique_ptr<Expression>> args;

            // clone the node
            unique_ptr<Statement> Clone() override;
        };
        
        // Property, node for property (foo: bar), contains "key" (the identifier, or the name for the value),
        // "value" (the actual value corresponding to the key)
        struct Property : Expression {
            NodeType GetType() override { return Prop; }
            
            // date the node contains
            string key; 
            unique_ptr<Expression> value; 

            // clone the node
            unique_ptr<Statement> Clone() override;
        };
        
        // NumericLiteral, node for numeric literal, contains "value" (numeric value)
        struct NumericLiteral : Expression {
            NodeType GetType() override { return NumLiteral; }
            
            // data the node contains
            int value = 0;

            // clones the node
            unique_ptr<Statement> Clone() override { return make_unique<NumericLiteral>(*this); }
        };
        
        // StringLiteral, node for string literal, contains "value" (string value)
        struct StringLiteral : Expression {
            NodeType GetType() override { return StrLiteral; }
            
            // data the node contains
            string value = "";

            // clones the node
            unique_ptr<Statement> Clone() override { return make_unique<StringLiteral>(*this); }
        };
        
        // ObjectLiteral, node for object literal, contains "properties" ({foo: bar}, array of Properties)
        struct ObjectLiteral : Expression {
            NodeType GetType() override { return ObjLiteral; }

            // data the node contains
            vector<unique_ptr<Property>> properties;

            // clones the node
            unique_ptr<Statement> Clone() override;
        };

        static void Debug(Statement& node, int depth = 0);
};