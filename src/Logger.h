#pragma once

#include <format>
#include <string>
#include <tuple>
#include <type_traits>

#include <QString>

/**
 * Macroses to wrap choosen log engine to "SMC" logger
 SMC_LOG_FATAL(message)
 SMC_LOG_ERROR(message {}, firstArg)
 SMC_LOG_WARN({} message {}, firstArg, secondArg)
 SMC_LOG_INFO(message, ...)
 SMC_LOG_DEBUG(message, ...)
**/

enum class LogLevel
{
    Fatal,
    Critical,
    Warning,
    Info,
    Debug,
};

using CustomLoggerHandler = void (*)(LogLevel level, const QString& msg);

void SMC_LOG_HANDLER_REGISTRATION(CustomLoggerHandler);

class RailroadControlLogger
{
// TODO: http://git.neokon.local:22580/root/RailroadControl/-/issues/822
// change singleton logger to logging service when SMC will switch to services use

public:
    static RailroadControlLogger& getInstance();
    void setHandler(CustomLoggerHandler handler);

    template<typename... Args>
    void logMessage(LogLevel level, const QString& qString, Args... args) const
    {
        auto converted = std::make_tuple(convertArg(args)...);
        try
        {
            const std::string formattedMessage = std::apply(
                [&](auto&&... cargs) {
                    return std::vformat(qString.toStdString(), std::make_format_args(cargs...));
                },
                converted);

            writeMessage(level, formattedMessage);
        }
        catch (const std::format_error& e)
        {
            writeMessage(level, std::format("[fmt_error: {0}] {1}", e.what(), qString.toStdString()));
        }
        catch (const std::exception& e)
        {
            writeMessage(level, std::format("[log_error: {0}] {1}", e.what(), qString.toStdString()));
        }
    }

private:
    CustomLoggerHandler pHandler = nullptr;

    RailroadControlLogger() = default;
    RailroadControlLogger(const RailroadControlLogger&) = delete;
    void operator=(const RailroadControlLogger&) = delete;

    void writeMessage(LogLevel level, const std::string& formattedMessage) const;

    std::string convertArg(const QString& arg) const;
    std::string convertArg(const QByteArray& arg) const;
    int convertArg(uint8_t arg) const;
    
    template<typename T>
    auto convertArg(T arg) const
    {
        if constexpr (std::is_enum_v<T>)
        {
            return static_cast<std::underlying_type_t<T>>(arg);
        }
        else
        {
            return arg;
        }
    }
};

#define SMC_LOG_FATAL(message, ...) RailroadControlLogger::getInstance().logMessage(LogLevel::Fatal, message,  ##__VA_ARGS__);
#define SMC_LOG_CRITICAL(message, ...) RailroadControlLogger::getInstance().logMessage(LogLevel::Critical, message,  ##__VA_ARGS__);
#define SMC_LOG_WARN(message, ...) RailroadControlLogger::getInstance().logMessage(LogLevel::Warning, message,  ##__VA_ARGS__);
#define SMC_LOG_INFO(message, ...) RailroadControlLogger::getInstance().logMessage(LogLevel::Info, message,  ##__VA_ARGS__);
#define SMC_LOG_DEBUG(message, ...) RailroadControlLogger::getInstance().logMessage(LogLevel::Debug, message,  ##__VA_ARGS__);
