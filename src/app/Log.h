#pragma once

#include <memory>
#include <string>
#include <spdlog/spdlog.h>

class Log
{
 public:
    static void Init(const std::string& logFilePath = "apex_editor.log");
    static void Shutdown();
    static void LogSystemInfo();

    static std::shared_ptr<spdlog::logger>& GetLogger() { return s_Logger; }
 private:
    static std::shared_ptr<spdlog::logger> s_Logger;
};

#define APEX_TRACE(...)    ::Log::GetLogger()->trace(__VA_ARGS__)
#define APEX_DEBUG(...)    ::Log::GetLogger()->debug(__VA_ARGS__)
#define APEX_INFO(...)     ::Log::GetLogger()->info(__VA_ARGS__)
#define APEX_WARN(...)     ::Log::GetLogger()->warn(__VA_ARGS__)
#define APEX_ERROR(...)    ::Log::GetLogger()->error(__VA_ARGS__)
#define APEX_CRITICAL(...) ::Log::GetLogger()->critical(__VA_ARGS__)