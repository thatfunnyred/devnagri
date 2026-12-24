#include "runtime/Values.hpp"

#include <memory>

unique_ptr<Values::NullVal> Values::MAKE_NULL()
{
    unique_ptr<NullVal> nullVal = make_unique<Values::NullVal>();
    return nullVal;
}

unique_ptr<Values::NumberVal> Values::MAKE_NUMBER(int num)
{
    unique_ptr<Values::NumberVal> numVal = make_unique<Values::NumberVal>();
    numVal->value = num;
    return numVal;
}

unique_ptr<Values::StringVal> Values::MAKE_STRING(string str)
{
    unique_ptr<Values::StringVal> stringVal = make_unique<Values::StringVal>();
    stringVal->value = str;
    return stringVal;
}

unique_ptr<Values::BoolVal> Values::MAKE_BOOL(bool value)
{
    unique_ptr<Values::BoolVal> boolVal = make_unique<Values::BoolVal>();
    boolVal->value = value;
    return boolVal;
}

unique_ptr<Values::NativeFnVal> Values::MAKE_NATIVE_FN(FunctionCall callback)
{
    auto nativeFnVal = make_unique<Values::NativeFnVal>();
    nativeFnVal->call = callback;
    return nativeFnVal;
}