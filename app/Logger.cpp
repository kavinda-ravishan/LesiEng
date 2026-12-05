#include <iostream>
#include "Logger.hpp"

Logger& Logger::Get() {
    static Logger s_logger;
    return s_logger;
}

void Logger::Log(const std::string msg, const Level level)
{
    Logger::Get().LogImpl(msg, level);
}

void Logger::SetLevel(const Level level) {
    Logger::Get().SetLevelImpl(level);
}

void Logger::LogImpl(const std::string msg, const Level level) {
    if(level >= _level) {
        std::clog << "[" << _s_levels_strs[static_cast<size_t>(level)] <<  "] " << msg << "\n";
    }
}

void Logger::SetLevelImpl(const Level level) {
    _level = level;
}