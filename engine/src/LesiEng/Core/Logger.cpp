#include <iostream>
#include <LesiEng/Core/logger.hpp>

Logger& Logger::Get() noexcept {
    static Logger s_logger;
    return s_logger;
}

void Logger::Log(const std::string msg, const Level level) noexcept {
    Logger::Get().LogImpl(msg, level);
}

void Logger::Log(const std::wstring msg, const Level level) noexcept {
    Logger::Get().LogImpl(msg, level);
}

void Logger::SetLevel(const Level level) noexcept {
    Logger::Get().SetLevelImpl(level);
}

void Logger::LogImpl(const std::string msg, const Level level) const noexcept {
    if(level >= _level) {
        std::clog << "[" << _s_levels_strs[static_cast<size_t>(level)] <<  "] " << msg << "\n";
    }
}

void Logger::LogImpl(const std::wstring msg, const Level level) const noexcept {
    if(level >= _level) {
        std::wclog << L"[" << _s_levels_wstrs[static_cast<size_t>(level)] <<  L"] " << msg << "\n";
    }
}

void Logger::SetLevelImpl(const Level level) noexcept {
    _level = level;
}