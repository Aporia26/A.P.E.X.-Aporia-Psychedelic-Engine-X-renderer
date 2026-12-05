#include "app/Log.h"
#include <filesystem>
#include <vector>
#include <glad/glad.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>

std::shared_ptr<spdlog::logger> Log::s_Logger = nullptr;

void Log::Init(const std::string& logFilePath)
{
    if(s_Logger) return;

    auto consoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    consoleSink->set_pattern("[%T] [%^%l%$] %v");

    std::vector<spdlog::sink_ptr> sinks = { consoleSink };

    if (!logFilePath.empty()) 
    {
        auto fileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(logFilePath, true);
        fileSink->set_pattern("[%Y-%m-%d %T.%e] [%l] %v");
        sinks.push_back(fileSink);
    }

    s_Logger = std::make_shared<spdlog::logger>("APEX", sinks.begin(), sinks.end());
    spdlog::register_logger(s_Logger);
    spdlog::set_default_logger(s_Logger);

#ifdef _DEBUG
    s_Logger->set_level(spdlog::level::trace);
#else
    s_Logger->set_level(spdlog::level::info);
#endif
    s_Logger->flush_on(spdlog::level::warn);

    APEX_INFO("Logger initialized");
}

void Log::LogSystemInfo() 
{
#if defined(_WIN32)
    const char* osName = "Windows";
#elif defined(__APPLE__)
    const char* osName = "macOS";
#elif defined(__linux__)
    const char* osName = "Linux";
#else
    const char* osName = "Unknown OS";
#endif

    std::error_code ec;
    auto cwd = std::filesystem::current_path(ec);

    APEX_INFO("OS: {}", osName);
    if (!ec) 
    {
        APEX_INFO("Working Directory: {}", cwd.string());
    }

    const char* glVersion  = reinterpret_cast<const char*>(glGetString(GL_VERSION));
    const char* glRenderer = reinterpret_cast<const char*>(glGetString(GL_RENDERER));
    const char* glVendor   = reinterpret_cast<const char*>(glGetString(GL_VENDOR));

    if (glVendor)   APEX_INFO("GPU Vendor: {}", glVendor);
    if (glRenderer) APEX_INFO("GPU Renderer: {}", glRenderer);
    if (glVersion)  APEX_INFO("OpenGL Version: {}", glVersion);
}

void Log::Shutdown() 
{
    if (s_Logger) {
        APEX_INFO("Shutting down logger");
        s_Logger->flush();
        spdlog::shutdown();
        s_Logger.reset();
    }
}