#pragma once
#include <string>

#define LOG_LEVELS \
    X(Info) \
    X(Warn) \
    X(Error)

class Logger final {
public:
    enum class Level {
        #define X(level) level, 
        LOG_LEVELS
        #undef X
    };

public:
    Logger(const Logger&) = delete;
    Logger(Logger&&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger& operator=(Logger&&) = delete;

    static Logger& Get();
    static void Log(const std::string msg, const Level level = Logger::Level::Info);
    static void SetLevel(const Level level);

private:
    Logger() = default;
    ~Logger() = default;

    void LogImpl(const std::string msg, const Level level);
    void SetLevelImpl(const Level level);

private:
    static constexpr std::string_view _s_levels_strs[] {
        #define X(level) #level, 
        LOG_LEVELS
        #undef X
    };

    Level _level{Level::Info};
};
