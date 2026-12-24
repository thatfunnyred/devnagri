#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <functional>

#include <memory>

#include "frontend/AST.hpp"

using namespace std;

class Environment;

class Values 
{
    public:
        enum ValueType {
            NullValue,
            NumberValue,
            StringValue,
            BoolValue,
            ObjectValue,
            NativeFnValue,
            FnValue
        };

        struct RuntimeVal {
            virtual ValueType GetType() = 0;
            virtual unique_ptr<RuntimeVal> Clone() = 0;
            virtual ~RuntimeVal() = default;
        };

        struct NullVal : RuntimeVal {
            ValueType GetType() override { return NullValue; }
            unique_ptr<RuntimeVal> Clone() override { return make_unique<NullVal>(*this); }
            string value = "null";
        };

        struct NumberVal : RuntimeVal {
            ValueType GetType() override { return NumberValue; }
            unique_ptr<RuntimeVal> Clone() override { return make_unique<NumberVal>(*this); }
            int value;
        };

        struct StringVal : RuntimeVal {
            ValueType GetType() override { return StringValue; }
            unique_ptr<RuntimeVal> Clone() override { return make_unique<StringVal>(*this); }
            string value;
        };

        struct BoolVal : RuntimeVal {
            ValueType GetType() override { return BoolValue; }
            unique_ptr<RuntimeVal> Clone() override { return make_unique<BoolVal>(*this); }
            bool value;
        };

        struct ObjectVal : RuntimeVal {
            ValueType GetType() override { return ObjectValue; }
            unique_ptr<unordered_map<string, unique_ptr<RuntimeVal>>> properties;

            unique_ptr<RuntimeVal> Clone() override {
                auto objNode = make_unique<ObjectVal>();

                auto clonedProperties = make_unique<unordered_map<string, unique_ptr<RuntimeVal>>>();

                for (const auto& [key, value] : *this->properties) {
                    clonedProperties->emplace(key, value->Clone());
                }

                objNode->properties = move(clonedProperties);

                return objNode;
            }
        };

        using FunctionCall = function<unique_ptr<Values::RuntimeVal>(unique_ptr<vector<unique_ptr<RuntimeVal>>>, Environment*)>;

        struct NativeFnVal : RuntimeVal {
            ValueType GetType() override { return NativeFnValue; }
            unique_ptr<RuntimeVal> Clone() override { return make_unique<NativeFnVal>(*this); }

            FunctionCall call;
        };

        struct FnVal : RuntimeVal {
            ValueType GetType() override { return FnValue; }
            unique_ptr<RuntimeVal> Clone() override 
            { 
                auto fnNode = make_unique<FnVal>();
                fnNode->name = this->name;
                fnNode->parameters = this->parameters;
                fnNode->declarationEnv = this->declarationEnv;

                auto clonedBody = make_unique<vector<unique_ptr<AST::Statement>>>();
                for(const auto& statement : *body)
                {
                    clonedBody->push_back(statement->Clone());
                }

                fnNode->body = move(clonedBody);

                return fnNode;
            }

            string name;
            vector<string> parameters;
            Environment* declarationEnv;
            unique_ptr<vector<unique_ptr<AST::Statement>>> body;
        };

        unique_ptr<NullVal> static MAKE_NULL();
        unique_ptr<NumberVal> static MAKE_NUMBER(int num);
        unique_ptr<StringVal> static MAKE_STRING(string str);
        unique_ptr<BoolVal> static MAKE_BOOL(bool value);
        unique_ptr<NativeFnVal> static MAKE_NATIVE_FN(FunctionCall callback);
};