#ifndef LOGGER_H_
#define LOGGER_H_
#include <iostream>
#include <fstream>
#include <string>
#include <mutex>
#include <chrono>
#include <iomanip>

enum class LogLevel{
    INFO,
    WARNING,
    ERROR
};


class Logger
{
public:
    static Logger& getInstance();
    void log(LogLevel level, const std::string& message);
    static Logger instance;
private:
    Logger();
    ~Logger();
    Logger(const Logger&) = delete;
    std::ofstream log_file_;
    std::mutex mtx_;
    std::string levelToString(LogLevel level) const;
};


#endif

