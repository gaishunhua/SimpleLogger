// Logger.h
#pragma once

#include <string>
namespace SimpleLogger {

    enum LogLevel {
        LOG_INFO = 0,
        LOG_WARN = 1,
        LOG_ERROR = 2
    };

    void InitLogger(const std::string& customDir = "");  // 可选初始化路径
    void SetLogLevel(LogLevel level);
    LogLevel GetLogLevel();
    std::string GetLastError();

    // 主日志函数
    void Log(LogLevel level, const std::string& msg);

    // 快捷宏
#define LogInfo(msg)  Log(LOG_INFO, msg)
#define LogWarn(msg)  Log(LOG_WARN, msg)
#define LogError(msg) Log(LOG_ERROR, msg)

}