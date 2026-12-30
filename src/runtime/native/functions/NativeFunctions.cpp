#include <iostream>

#include "runtime/native/functions/NativeFunctions.hpp"

unique_ptr<Values::RuntimeVal> NativeFunctions::print(unique_ptr<vector<unique_ptr<Values::RuntimeVal>>> args, Environment* env)
{
    if (!args) return Values::MAKE_NULL();

    for (const auto& arg : *args)
    {
        switch (arg->GetType())
        {
            case Values::NullValue:
                cout << "null";
                break;

            case Values::NumberValue:
                cout << static_cast<Values::NumberVal*>(arg.get())->value;
                break;

            case Values::StringValue:
                cout << static_cast<Values::StringVal*>(arg.get())->value;
                break;

            case Values::BoolValue:
                cout << (static_cast<Values::BoolVal*>(arg.get())->value ? "true" : "false");
                break;

            case Values::ObjectValue:
                cout << "[object Object]";
                break;

            case Values::NativeFnValue:
                cout << "[native function]";
                break;
        }

        cout << " ";
    }

    cout << endl;

    return Values::MAKE_NULL();
}

unique_ptr<Values::RuntimeVal> NativeFunctions::getInput(unique_ptr<vector<unique_ptr<Values::RuntimeVal>>> args, Environment* env)
{
    string input;
    cin >> input;

    return Values::MAKE_STRING(input);
}

unique_ptr<Values::RuntimeVal> NativeFunctions::toint(unique_ptr<vector<unique_ptr<Values::RuntimeVal>>> args, Environment* env)
{
    if (!args) return Values::MAKE_NULL();

    int num = stoi(static_cast<Values::StringVal*>(args->at(0).get())->value);
    
    return Values::MAKE_NUMBER(num);
}