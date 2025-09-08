#pragma once

#include <memory>
#include <mutex>

#include "FileLogger.h"
#include "ConsoleLogger.h"

//#define DISABLE_LOG
//#define DISABLE_CONTEXT

#ifdef DISABLE_LOG
#define LOG(logger, level, context, ...) { }
#else
#define LOG(logger, level, context, ...) { logger.Log(level, context, __VA_ARGS__); }
#endif

#ifdef DISABLE_CONTEXT
#define LOG_DBG(...)  LOG(Trace::Logger::Instance(), Trace::SeverityLevel::SL_DEBUG, Trace::LogContext(), __VA_ARGS__)
#define LOG_INFO(...)  LOG(Trace::Logger::Instance(), Trace::SeverityLevel::SL_INFO, Trace::LogContext(), __VA_ARGS__)
#define LOG_WARN(...)  LOG(Trace::Logger::Instance(), Trace::SeverityLevel::SL_WARNING, Trace::LogContext(), __VA_ARGS__)
#define LOG_ERROR(...)  LOG(Trace::Logger::Instance(), Trace::SeverityLevel::SL_ERROR, Trace::LogContext(), __VA_ARGS__)
#define LOG_FAIL(...)  LOG(Trace::Logger::Instance(), Trace::SeverityLevel::SL_FAILURE, Trace::LogContext(), __VA_ARGS__)
#else
#define LOG_DBG(...)  LOG(Trace::Logger::Instance(), Trace::SeverityLevel::SL_DEBUG, Trace::LogContext(__FILE__, __FUNCTION__, __LINE__), __VA_ARGS__)
#define LOG_INFO(...)  LOG(Trace::Logger::Instance(), Trace::SeverityLevel::SL_INFO, Trace::LogContext(__FILE__, __FUNCTION__, __LINE__), __VA_ARGS__)
#define LOG_WARN(...)  LOG(Trace::Logger::Instance(), Trace::SeverityLevel::SL_WARNING, Trace::LogContext(__FILE__, __FUNCTION__, __LINE__), __VA_ARGS__)
#define LOG_ERROR(...)  LOG(Trace::Logger::Instance(), Trace::SeverityLevel::SL_ERROR, Trace::LogContext(__FILE__, __FUNCTION__, __LINE__), __VA_ARGS__)
#define LOG_FAIL(...)  LOG(Trace::Logger::Instance(), Trace::SeverityLevel::SL_FAILURE, Trace::LogContext(__FILE__, __FUNCTION__, __LINE__), __VA_ARGS__)
#endif

namespace Trace
{
	/*
	* This singleton class implements the manager of the logger job.
	*/
	class Logger
	{
	public:
		static Logger& Instance();
		void Clear();
		void Log(const SeverityLevel level, const LogContext& context, const char* format_message, ...);
		void Add(std::unique_ptr<BaseLogger> logger);
		void Initialize(std::filesystem::path log_dir, bool isLogOnFileEnabled, bool isLogOnConsoleEnabled, SeverityLevel logOnFileSeverity, SeverityLevel logOnConsoleSeverity);

	protected:
		Logger();
		Logger(const Logger&) = delete;
		virtual ~Logger();

	private:
		std::string GenerateLogMessage(const SeverityLevel level, const LogContext& context, const char* format_message, va_list va_args);

		std::mutex mutex_;
		std::vector< std::unique_ptr<BaseLogger>> concrete_loggers_;
	};

}

