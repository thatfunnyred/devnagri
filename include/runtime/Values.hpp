#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <functional>

#include <memory>

using namespace std;

class Environment;

class Values 
{
    public:
        enum ValueType {
            NullValue,
            NumberValue,
            BoolValue,
            ObjectValue,
            NativeFnValue
        };

        struct RuntimeVal {
            virtual ValueType GetType() = 0;
            virtual unique_ptr<RuntimeVal> Clone() = 0;
            virtual ~RuntimeVal() = default;
        };

        struct NullVal : RuntimeVal {
            ValueType GetType() override { return NullValue; }
            unique_ptr<RuntimeVal> Clone() override { return make_unique<NullVal>(*this); };
            string value = "null";
        };

        struct NumberVal : RuntimeVal {
            ValueType GetType() override { return NumberValue; }
            unique_ptr<RuntimeVal> Clone() override { return make_unique<NumberVal>(*this); };
            int value;
        };

        struct BoolVal : RuntimeVal {
            ValueType GetType() override { return BoolValue; }
            unique_ptr<RuntimeVal> Clone() override { return make_unique<BoolVal>(*this); };
            bool value;
        };

        struct ObjectVal : RuntimeVal {
            ValueType GetType() override { return ObjectValue; }
            unique_ptr<unordered_map<string, unique_ptr<RuntimeVal>>> properties;

            unique_ptr<RuntimeVal> Clone() override {
                auto cloned = make_unique<ObjectVal>();

                cloned->properties = make_unique<unordered_map<string, unique_ptr<RuntimeVal>>>();

                if (properties) {
                    for (const auto& [key, value] : *properties) {
                        cloned->properties->emplace(key, value->Clone());
                    }
                }

                return cloned;
            }
        };

        using FunctionCall = function<unique_ptr<Values::RuntimeVal>(unique_ptr<vector<unique_ptr<RuntimeVal>>>, Environment*)>;

        struct NativeFnVal : RuntimeVal {
            ValueType GetType() override { return NativeFnValue; }
            
            unique_ptr<RuntimeVal> Clone() override { return make_unique<NativeFnVal>(*this); }

            FunctionCall call;
        };

        unique_ptr<NullVal> static MAKE_NULL();
        unique_ptr<NumberVal> static MAKE_NUMBER(int num);
        unique_ptr<BoolVal> static MAKE_BOOL(bool value);
        unique_ptr<NativeFnVal> static MAKE_NATIVE_FN(FunctionCall callback);
};