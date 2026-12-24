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
            StrLiteral,
            Ident,
            BinaryExpr,
            BinaryCompr,
            AssignmentExpr,
            VarDeclar,
            FnDeclar,
            IfStmt,
            MemberExpr,
            CallExpr,
            ObjLiteral,
            Prop
        };

        struct Statement {
            virtual NodeType GetType() = 0;
            virtual unique_ptr<Statement> Clone() = 0;

            virtual ~Statement() = default;
        };

        struct Program : Statement {
            NodeType GetType() override { return Progr; }
            
            vector<unique_ptr<Statement>> body;

            unique_ptr<Statement> Clone() override
            { 
                auto program = make_unique<Program>();
                
                vector<unique_ptr<Statement>> clonedBody;
                for(const auto& stmt : this->body)
                {
                    clonedBody.push_back(stmt->Clone());
                }

                program->body = move(clonedBody);

                return program;
            }
        };
        
        struct Expression : Statement { };
        
        struct VarDeclaration : Statement {
            NodeType GetType() override { return VarDeclar; }
            
            bool isConstant;
            string identifier;
            optional<unique_ptr<Expression>> value;
            
            unique_ptr<Statement> Clone() override 
            { 
                auto varDec = make_unique<VarDeclaration>();
                varDec->isConstant = this->isConstant;
                varDec->identifier = this->identifier;

                if(this->value.has_value())
                {
                    auto valStmt = this->value.value()->Clone();
                    unique_ptr<Expression> valExpr(static_cast<Expression*>(valStmt.release()));
                    varDec->value = move(valExpr);
                }

                return varDec;
            }
        };
        
        struct FnDeclaration : Statement {
            NodeType GetType() override { return FnDeclar; }
            
            string name;
            vector<string> parameters;
            unique_ptr<vector<unique_ptr<Statement>>> body;

            unique_ptr<vector<unique_ptr<Statement>>> CloneBody() {
                auto clonedBody = make_unique<vector<unique_ptr<Statement>>>();

                for(const auto& statement : *body)
                {
                    clonedBody->push_back(statement->Clone());
                }

                return clonedBody;
            }

            unique_ptr<Statement> Clone() override 
            {
                auto fnDec = make_unique<FnDeclaration>();

                fnDec->name = this->name;
                fnDec->parameters = this->parameters;
                fnDec->body = move(this->CloneBody());

                return fnDec;
            }
        };
        
        struct IfStatement : Statement {
            NodeType GetType() override { return IfStmt; }
            
            unique_ptr<Expression> stmt;
            optional<unique_ptr<vector<unique_ptr<Statement>>>> bodyTRUE;
            optional<unique_ptr<vector<unique_ptr<Statement>>>> bodyFALSE;

            unique_ptr<Statement> Clone() override 
            {
                auto ifStmt = make_unique<IfStatement>();

                ifStmt->stmt.reset(static_cast<Expression*>(this->stmt->Clone().release()));
                
                if(this->bodyTRUE.has_value())
                {
                    ifStmt->bodyTRUE = make_unique<vector<unique_ptr<Statement>>>();

                    for(const auto& statement : *this->bodyTRUE.value())
                    {
                        ifStmt->bodyTRUE.value()->push_back(statement->Clone());
                    }
                }

                if(this->bodyFALSE.has_value())
                {
                    ifStmt->bodyFALSE = make_unique<vector<unique_ptr<Statement>>>();

                    for(const auto& statement : *this->bodyFALSE.value())
                    {
                        ifStmt->bodyFALSE.value()->push_back(statement->Clone());
                    }
                }

                return ifStmt;
            }
        };
        
        struct NumericLiteral : Expression {
            NodeType GetType() override { return NumLiteral; }
            unique_ptr<Statement> Clone() override { return make_unique<NumericLiteral>(*this); }

            int value = 0;
        };
        
        struct StringLiteral : Expression {
            NodeType GetType() override { return StrLiteral; }
            unique_ptr<Statement> Clone() override { return make_unique<StringLiteral>(*this); }

            string value = "";
        };

        struct AssignmentExpression : Expression {
            NodeType GetType() override { return AssignmentExpr; }
            
            unique_ptr<Expression> assigne; 
            unique_ptr<Expression> value;

            unique_ptr<Statement> Clone() override 
            { 
                auto assignExpr = make_unique<AssignmentExpression>();

                auto assigneStmt = this->assigne->Clone();
                auto valueStmt = this->value->Clone();

                assignExpr->assigne.reset(static_cast<Expression*>(assigneStmt.release()));
                assignExpr->value.reset(static_cast<Expression*>(valueStmt.release()));

                return assignExpr;
            }   
        };
        
        struct Identifier : Expression {
            NodeType GetType() override { return Ident; }
            unique_ptr<Statement> Clone() override { return make_unique<Identifier>(*this); }
            
            string symbol;
        };
        
        struct BinaryExpression : Expression {
            NodeType GetType() override { return BinaryExpr; }
            
            unique_ptr<Expression> left;
            unique_ptr<Expression> right;
            string oper;

            unique_ptr<Statement> Clone() override 
            { 
                auto binaryExpr = make_unique<BinaryExpression>();

                auto leftStmt = this->left->Clone();
                auto rightStmt = this->right->Clone();

                binaryExpr->oper = this->oper;
                binaryExpr->left.reset(static_cast<Expression*>(leftStmt.release()));
                binaryExpr->right.reset(static_cast<Expression*>(rightStmt.release()));
            
                return binaryExpr;
            }  
        };
        
        struct BinaryComparison : Expression {
            NodeType GetType() override { return BinaryCompr; }
            
            unique_ptr<Expression> left;
            unique_ptr<Expression> right;
            string compr;

            unique_ptr<Statement> Clone() override 
            { 
                auto binaryCompr = make_unique<BinaryComparison>();

                auto leftStmt = this->left->Clone();
                auto rightStmt = this->right->Clone();

                binaryCompr->compr = this->compr;
                binaryCompr->left.reset(static_cast<Expression*>(leftStmt.release()));
                binaryCompr->right.reset(static_cast<Expression*>(rightStmt.release()));
            
                return binaryCompr;
            }  
        };
        
        struct CallExpression : Expression {
            NodeType GetType() override { return CallExpr; }
            
            unique_ptr<Expression> caller;
            unique_ptr<vector<unique_ptr<Expression>>> args;

            unique_ptr<Statement> Clone() override
            { 
                auto callExpr = make_unique<CallExpression>();
                
                unique_ptr<Statement> callStmt = this->caller->Clone();
                callExpr->caller.reset(static_cast<Expression*>(callStmt.release()));
                
                auto clonedArgs = make_unique<vector<unique_ptr<Expression>>>();
                for(const auto& arg : *this->args)
                {
                    unique_ptr<Statement> argStmt = arg->Clone();
                    clonedArgs->push_back(unique_ptr<Expression>(static_cast<Expression*>(argStmt.release())));
                }

                callExpr->args = move(clonedArgs);

                return callExpr;
            }
        };
        
        struct MemberExpression : Expression {
            NodeType GetType() override { return MemberExpr; }

            unique_ptr<Expression> object;
            unique_ptr<Expression> property;
            bool computed;

            unique_ptr<Statement> Clone() override 
            { 
                auto memberExpr = make_unique<MemberExpression>();

                auto objStmt = this->object->Clone();
                auto propStmt = this->property->Clone();

                memberExpr->computed = this->computed;
                memberExpr->object.reset(static_cast<Expression*>(objStmt.release()));
                memberExpr->property.reset(static_cast<Expression*>(propStmt.release()));
            
                return memberExpr;
            }
        };
        
        struct Property : Expression {
            NodeType GetType() override { return Prop; }
            
            string key; 
            optional<unique_ptr<Expression>> value; 

            unique_ptr<Statement> Clone() override 
            { 
                auto prop = make_unique<Property>();

                if(this->value.has_value())
                {
                    auto valueStmt = this->value.value()->Clone();
                    unique_ptr<Expression> valExpr(static_cast<Expression*>(valueStmt.release()));
                    prop->value = move(valExpr);
                }

                prop->key = this->key;
            
                return prop;
            }
        };
        
        struct ObjectLiteral : Expression {
            NodeType GetType() override { return ObjLiteral; }

            unique_ptr<vector<unique_ptr<Property>>> properties;

            unique_ptr<Statement> Clone() override
            { 
                auto objLiteral = make_unique<ObjectLiteral>();
                
                auto clonedprops = make_unique<vector<unique_ptr<Property>>>();
                for(const auto& prop : *this->properties)
                {
                    unique_ptr<Statement> propStmt = prop->Clone();
                    clonedprops->push_back(unique_ptr<Property>(static_cast<Property*>(propStmt.release())));
                }

                objLiteral->properties = move(clonedprops);

                return objLiteral;
            }
        };

        static void Debug(Statement& node, int depth = 0);
};