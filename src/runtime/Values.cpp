#include "runtime/Values.hpp"

#include <memory>

std::unique_ptr<Values::NullVal> Values::MAKE_NULL()
{
    std::unique_ptr<NullVal> nullVal = std::make_unique<Values::NullVal>();
    return nullVal;
}

std::unique_ptr<Values::NumberVal> Values::MAKE_NUMBER(int num)
{
    std::unique_ptr<Values::NumberVal> numVal = std::make_unique<Values::NumberVal>();
    numVal->value = num;
    return numVal;
}

std::unique_ptr<Values::BoolVal> Values::MAKE_BOOL(bool value)
{
    std::unique_ptr<Values::BoolVal> boolVal = std::make_unique<Values::BoolVal>();
    boolVal->value = value;
    return boolVal;
}