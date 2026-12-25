#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>
#include "Backend/Logger/logger.hpp"

Logger::Logger(const std::string& logFileName) {
    logFile_.open(logFileName, std::ios::app);
    //Append to logFileName
    if (!logFile_.is_open()) {
        std::cerr << "Error: Unable to open log file\n";
    }
}
Logger::~Logger() {
    logFile_.close();

}

void Logger::log(LogLevel level, const std::string& logMessage){
    if (!logFile_.is_open()) return;
    auto current_time = std::chrono::system_clock::now();
    const time_t current_time_t = std::chrono::system_clock::to_time_t(current_time);

    char timeBuffer[20]; //Holds "YYYY-MM-DD HH:MM:SS"
    std::strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", std::localtime(&current_time_t));
    //stftime fills timeBuffer with formatted time string
    std::ostringstream logEntry;
    logEntry << "[" << timeBuffer << "] " << levelToString(level) << ": " << logMessage << "\n";
    
    //Output to Terminal
    //std::clog << logEntry.str();

    //Output to Log file
    if (logFile_.is_open()) {
        logFile_ << logEntry.str();
        logFile_.flush();
    }
    

}

std::string Logger::levelToString(LogLevel level) {
    switch(level) {
        case DEBUG:
            return "DEBUG";
        case INFO:
            return "INFO";
        case WARNING:
            return "WARNING";
        case ERROR:
            return "ERROR";
        case CRITICAL:
            return "CRITICAL";
        default:
            return "UNKNOWN";
    }
}


























