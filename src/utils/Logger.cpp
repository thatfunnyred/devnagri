#include "utils/Logger.hpp"

#include <iostream>

void Logger::Log(Logger::LOG_TYPE type, string message)
{
    switch(type)
    {
        case Logger::INFO:
            cout << Logger::BLUE << "INFO: " << Logger::RESET << message << endl; 
            break;
        case Logger::SUCCESS:
            cout << Logger::GREEN << "SUCCESS: " << Logger::RESET << message << endl; 
            break;
        case Logger::WARNING:
            cerr << Logger::YELLOW << "WARNING: " << message << Logger::RESET << endl; 
            break;
        case Logger::ERROR:
            cerr << Logger::RED << "ERROR: " << message << Logger::RESET << endl; 
            break;
    }
}