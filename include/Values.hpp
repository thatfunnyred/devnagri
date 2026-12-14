#pragma once
#include <string>

#include <memory>

class Values 
{
    public:
        enum ValueType {
            NullValue,
            NumberValue
        };

        struct RuntimeVal {
            virtual ValueType GetType() = 0;
            virtual std::unique_ptr<RuntimeVal> Clone() = 0;
            virtual ~RuntimeVal() = default;
        };

        struct NullVal : RuntimeVal {
            ValueType GetType() override { return NullValue; }
            std::unique_ptr<RuntimeVal> Clone() override { return std::make_unique<NullVal>(*this); };
            std::string value = "null";
        };

        struct NumberVal : RuntimeVal {
            ValueType GetType() override { return NumberValue; }
            std::unique_ptr<RuntimeVal> Clone() override { return std::make_unique<NumberVal>(*this); };
            int value;
        };

        std::unique_ptr<NullVal> static MAKE_NULL();

        std::unique_ptr<NumberVal> static MAKE_NUMBER(int num);
};