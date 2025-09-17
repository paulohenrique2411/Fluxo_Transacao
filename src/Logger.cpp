#include "Logger.h"

using namespace std;

Logger& Logger::getInstance(){
    static Logger instance;
    return instance;
}

Logger::Logger(){
    log_file_.open("banco_app.log", ios::out | ios::app);
    if (!log_file_.is_open())
    {
        cout << "ERRO CRITICO: Nao foi possivel abrir o arquivo de log." << endl;
    }
     
}

Logger::~Logger(){
    if(log_file_.is_open()){
        log_file_.close();
    }
}

void Logger::log(LogLevel level, const string& message){
    scoped_lock<mutex> lock(mtx_);

    if(!log_file_.is_open()) return;

    auto now = chrono::system_clock::now();
    auto time_t_now = chrono::system_clock::to_time_t(now);

    log_file_ << "[" << put_time(localtime_r(&time_t_now, &local_time_info), "%Y-%m-%d %H:%M:%S") << "] "
    << "["<< levelToString(level) << "] " << message << endl;
}

string Logger::levelToString(LogLevel level) const {
    switch (level)
    {
    case LogLevel::INFO: return "INFO";
    case LogLevel::WARNING: return "WARNING";
    case LogLevel::ERROR: return "ERROR";
    default:            return "UNKNOWN";
    }
}