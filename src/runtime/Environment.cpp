#include "runtime/Environment.hpp"

#include <memory>
#include <iostream>
#include <unordered_map>

using namespace std;

unique_ptr<Values::RuntimeVal> Environment::DeclareVar(string varName, unique_ptr<Values::RuntimeVal> value)
{
    if(variables.find(varName) != variables.end())
    {
        std::cerr << "Cannot redeclare a variable that has already been declared." << std::endl;
    }

    variables[varName] = move(value);
    return value;
}

unique_ptr<Values::RuntimeVal> Environment::AssignVar(string varName, unique_ptr<Values::RuntimeVal> value)
{
    Environment* env = Resolve(varName);
    
    env->variables[varName] = move(value);
    return value;
}

Values::RuntimeVal* Environment::LookupVar(string varName) 
{
    Environment* env = Resolve(varName);
    
    return env->variables[varName].get();
}

Environment* Environment::Resolve(string varName) 
{
    if(variables.find(varName) != variables.end())
    {
        return this;
    }

    if(!parent)
    {
        cerr << "The variable with identifier " << varName << " does not exist in the current context." << endl;
        exit(0);
    }

    return parent->Resolve(varName);
}