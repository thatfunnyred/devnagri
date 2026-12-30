#include "runtime/Environment.hpp"
#include "runtime/Values.hpp"

#include <vector>
#include <algorithm>
#include <memory>
#include <iostream>
#include <unordered_map>

#include "runtime/native/functions/NativeFunctions.hpp"

int Environment::createDefaultScope()
{
    DeclareVar("NULL", Values::MAKE_NULL(), true);
    DeclareVar("TRUE", Values::MAKE_BOOL(true), true);
    DeclareVar("FALSE", Values::MAKE_BOOL(false), true);
    
    DeclareVar("PRINT", Values::MAKE_NATIVE_FN(&NativeFunctions::print), true);
    DeclareVar("GETINPUT", Values::MAKE_NATIVE_FN(&NativeFunctions::getInput), true);
    DeclareVar("TOINT", Values::MAKE_NATIVE_FN(&NativeFunctions::toint), true);

    return 0;
}

unique_ptr<Values::RuntimeVal> Environment::DeclareVar(string varName, unique_ptr<Values::RuntimeVal> value, bool isConstant)
{
    if(variables.find(varName) != variables.end())
    {
        cerr << "Cannot redeclare a variable that has already been declared." << endl;
        exit(0);
    }

    variables[varName] = value->Clone();

    if(isConstant)
    {
        constants.push_back(varName);
    }

    return value;
}

unique_ptr<Values::RuntimeVal> Environment::AssignVar(string varName, unique_ptr<Values::RuntimeVal> value)
{
    auto env = Resolve(varName);
    if(!env.has_value())
    {
        cerr << "variable not defined in the current context." << endl;
        exit(0);
    }
    
    if(find(env.value()->constants.begin(), env.value()->constants.end(), varName) != env.value()->constants.end())
    {
        cerr << "Cannot assign a value to a constant variable." << endl;
        exit(0);
    }

    env.value()->variables[varName] = value->Clone();
    return value;
}

unique_ptr<Values::RuntimeVal> Environment::LookupVar(string varName) 
{
    auto env = Resolve(varName);
    if(env.has_value())
    {
        return env.value()->variables[varName]->Clone();
    }
    
    return Values::MAKE_NULL();
}

optional<Environment*> Environment::Resolve(string varName) 
{
    if(variables.find(varName) != variables.end())
    {
        return this;
    }

    if(!parent)
    {
        cerr << "The variable with identifier " << varName << " does not exist in the current context." << endl;
        return nullopt;
        // exit(0);
    }

    return parent->Resolve(varName);
}