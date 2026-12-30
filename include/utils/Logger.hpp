#pragma once

#include <string>

using namespace std;

class Logger 
{
    public:

        enum LOG_TYPE {
            INFO,
            SUCCESS,
            WARNING,
            ERROR
        };

        void static Log(LOG_TYPE type, string message);

    private:
        const inline static string RESET = "\033[0m";
        const inline static string RED = "\033[31m";
        const inline static string GREEN = "\033[32m";
        const inline static string YELLOW = "\033[33m";
        const inline static string BLUE = "\033[34m";
};