#pragma once

#include <vector>

#include "runtime/Values.hpp"
#include "runtime/Environment.hpp"

using namespace std;

class NativeFunctions
{
    public:
        unique_ptr<Values::RuntimeVal> static print(unique_ptr<vector<unique_ptr<Values::RuntimeVal>>> args, Environment* env);
        unique_ptr<Values::RuntimeVal> static getInput(unique_ptr<vector<unique_ptr<Values::RuntimeVal>>> args, Environment* env);
        unique_ptr<Values::RuntimeVal> static toint(unique_ptr<vector<unique_ptr<Values::RuntimeVal>>> args, Environment* env);
};