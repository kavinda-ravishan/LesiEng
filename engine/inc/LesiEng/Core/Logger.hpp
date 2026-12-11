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

    static Logger& Get() noexcept;
    static void Log(const std::string msg, const Level level = Logger::Level::Info) noexcept;
    static void Log(const std::wstring msg, const Level level = Logger::Level::Info) noexcept;
    static void SetLevel(const Level level) noexcept;

private:
    Logger() = default;
    ~Logger() = default;

    void LogImpl(const std::string msg, const Level level) const noexcept;
    void LogImpl(const std::wstring msg, const Level level) const noexcept;
    void SetLevelImpl(const Level level) noexcept;

private:
    static constexpr std::string_view _s_levels_strs[] {
        #define X(level) #level, 
        LOG_LEVELS
        #undef X
    };

    static constexpr std::wstring_view _s_levels_wstrs[] {
        #define X(level) L#level, 
        LOG_LEVELS
        #undef X
    };

    Level _level{Level::Info};
};
