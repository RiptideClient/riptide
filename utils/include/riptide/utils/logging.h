#pragma once

#include <string>
#include <chrono>
#include <print>

namespace riptide::utils {

inline constexpr const std::string COLOR_RESET = "\33[0m";
inline constexpr const std::string COLOR_CYAN = "\33[1;36m";
inline constexpr const std::string COLOR_GREEN = "\33[1;32m";
inline constexpr const std::string COLOR_YELLOW = "\33[1;33m";
inline constexpr const std::string COLOR_RED = "\033[1;31m";
inline constexpr const std::string COLOR_PURPLE = "\033[1;35m";
inline constexpr const std::string COLOR_GRAY = "\33[0;90m";

enum class LogLevel {
    Debug, //< Information for the programmer
    Info, //< Information for the user and the programmer
    Ok, //< Operation successfull
    Warn, //< Something not recommended happened
    Err, //< Operation failed
    Fatal //< Everything has been fucked up
};

constexpr const std::string log_level_to_string(LogLevel level)
{
    switch (level) {
    case LogLevel::Debug:
        return COLOR_GRAY + "DEBUG" + COLOR_RESET;
    case LogLevel::Info:
        return COLOR_CYAN + "INFO" + COLOR_RESET;
    case LogLevel::Ok:
        return COLOR_GREEN + "OK" + COLOR_RESET;
    case LogLevel::Warn:
        return COLOR_YELLOW + "WARNING" + COLOR_RESET;
    case LogLevel::Err:
        return COLOR_RED + "ERROR" + COLOR_RESET;
    case LogLevel::Fatal:
        return COLOR_PURPLE + "FATAL" + COLOR_RESET;
    }
}

/**
 * @brief Display a log with the full current time, a colorful log type and a
 * formattable message.
 *
 * @param level log level
 * @param fmt message to format
 * @param args arguments to format the message
 */
template<typename... Args>
void log(LogLevel level, std::format_string<Args...> fmt, Args &&...args)
{
    std::string level_str = log_level_to_string(level);
    std::string time = std::format("{:%F %T %Z}", std::chrono::zoned_time{
        std::chrono::current_zone(),
        std::chrono::system_clock::now()
    });
    auto formatted = std::format(fmt, std::forward<Args &&>(args)...);
    std::println("{}[{}]{} {}: {}", COLOR_GRAY, time, COLOR_RESET, level_str, formatted);
}

template<typename... Args>
void debug(std::format_string<Args...> fmt, Args &&...args)
{
    log(LogLevel::Debug, fmt, std::forward<Args &&>(args)...);
}

template<typename... Args>
void info(std::format_string<Args...> fmt, Args &&...args)
{
    log(LogLevel::Info, fmt, std::forward<Args &&>(args)...);
}

template<typename... Args>
void ok(std::format_string<Args...> fmt, Args &&...args)
{
    log(LogLevel::Ok, fmt, std::forward<Args &&>(args)...);
}

template<typename... Args>
void warn(std::format_string<Args...> fmt, Args &&...args)
{
    log(LogLevel::Warn, fmt, std::forward<Args &&>(args)...);
}

template<typename... Args>
void err(std::format_string<Args...> fmt, Args &&...args)
{
    log(LogLevel::Err, fmt, std::forward<Args &&>(args)...);
}

template<typename... Args>
void fatal(std::format_string<Args...> fmt, Args &&...args)
{
    log(LogLevel::Fatal, fmt, std::forward<Args &&>(args)...);
}

} // namespace riptide::utils