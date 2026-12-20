#pragma once

#include <unordered_map>
#include <vector>
#include <memory>
#include <optional>

#include "runtime/Values.hpp"

using namespace std;

class Environment
{
    private:
        Environment* parent;
        unordered_map<string, unique_ptr<Values::RuntimeVal>> variables;
        vector<string> constants;

        int createDefaultScope();

    public:
        Environment(Environment* parentEnv = nullptr) : parent(parentEnv) 
        {
            if(parentEnv == nullptr)
            {
                createDefaultScope();
            }
        }

        unique_ptr<Values::RuntimeVal> DeclareVar(string varName, unique_ptr<Values::RuntimeVal> value, bool isConstant);
        unique_ptr<Values::RuntimeVal> AssignVar(string varName, unique_ptr<Values::RuntimeVal> value);
        unique_ptr<Values::RuntimeVal> LookupVar(string varName);
        optional<Environment*> Resolve(string varName);
};