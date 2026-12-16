#include "runtime/Environment.hpp"

#include <vector>
#include <algorithm>
#include <memory>
#include <iostream>
#include <unordered_map>

using namespace std;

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
    Environment* env = Resolve(varName);
    
    if(find(env->constants.begin(), env->constants.end(), varName) != env->constants.end())
    {
        cerr << "Cannot assign a value to a constant variable." << endl;
        exit(0);
    }

    env->variables[varName] = value->Clone();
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