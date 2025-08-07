// Logger.cpp
#include "SimpleLogger.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <mutex>
namespace SimpleLogger {

static thread_local std::string g_lastError;
static thread_local LogLevel g_logLevel = LOG_INFO;

static std::mutex logMutex;
static std::string g_customLogDir;

// ---- 工具函数 ----
static std::string GetTimeString() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    char buf[32];
#if defined(_WIN32)
    struct tm tmBuf;
    localtime_s(&tmBuf, &t);
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tmBuf);
#else
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
#endif
    return std::string(buf);
}

static std::string GetDateString() {
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d");
    return oss.str();
}

static std::string GetLogFilePath() {
    static std::string logPath;
    static std::once_flag flag;

    std::call_once(flag, []() {
        std::string logDir;
        if (!g_customLogDir.empty()) {
            logDir = g_customLogDir;
        }
        else {
            logDir = std::filesystem::current_path().string() + "/AlgLog";
        }

        std::filesystem::create_directories(logDir);
        logPath = logDir + "/alglog_" + GetDateString() + ".txt";
    });

    return logPath;
}

// ---- 外部接口实现 ----

void InitLogger(const std::string& customDir) {
    g_customLogDir = customDir;
}

void SetLogLevel(LogLevel level) {
    g_logLevel = level;
}

LogLevel GetLogLevel() {
    return g_logLevel;
}

std::string GetLastError() {
    return g_lastError;
}

void Log(LogLevel level, const std::string& msg) {
    if (level >= g_logLevel)
    {
        std::string levelStr;
        switch (level)
        {
        case LOG_INFO: levelStr = "INFO"; break;
        case LOG_WARN: levelStr = "WARN"; break;
        case LOG_ERROR: levelStr = "ERROR"; break;
        default: levelStr = "LOG"; break;
        }

        std::string logMsg = "[" + GetTimeString() + "][" + levelStr + "] " + msg;

        // 写入文件
        {
            std::lock_guard<std::mutex> lock(logMutex);
            std::ofstream ofs(GetLogFilePath(), std::ios::app);
            if (ofs.is_open()) {
                ofs << logMsg << std::endl;
            }
            else {
                std::cerr << "Logger: Cannot open log file" << std::endl;
            }
        }

        // 控制台输出
        std::cout << logMsg << std::endl;

        if (level == LOG_ERROR) g_lastError = msg;
    }
}
}