#pragma once
#include <fstream>

enum LogLevel { DEBUG, INFO, WARNING, ERROR, CRITICAL};

class Logger {
public:
    Logger() = default;
    Logger(const std::string& logFileName);
    void log(LogLevel level, const std::string& logMessage);
   //Destructor 
    ~Logger();
private:
    std::ofstream logFile_;
    std::string levelToString(LogLevel level);

}; 
