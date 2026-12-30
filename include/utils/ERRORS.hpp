#pragma once 

#include <string>
#include <vector>

using namespace std;

class ERRORS
{
    public: 
        enum ERROR_CODE
        {
            UNRECOGNISED_CHARACTER,
            UNTERMINATED_STRING_LITERAL
        };

        string static GenerateError(ERROR_CODE code, vector<string> data)
        {
            switch(code)
            {
                case UNRECOGNISED_CHARACTER:
                    return "Unrecognised character found in source code, at line " + data[0];
                case UNTERMINATED_STRING_LITERAL:
                    return "Unterminated string literal found in source code, created at line " + data[0] + ", did you forget a quotation mark?";
                default:
                    return "";
            }
        }
};