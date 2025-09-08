#include <cstdarg>
#include <algorithm>

#include "Logger.h"

namespace Trace
{

Logger& Logger::Instance()
{
	static Logger logInstance;
	return logInstance;
}

Logger::Logger()
{
	concrete_loggers_.reserve(2);
}

Logger::~Logger()
{}

void Logger::Initialize(
	std::filesystem::path log_dir,
	bool log_on_file_enabled,
	bool log_on_console_enabled,
	SeverityLevel file_log_severity,
	SeverityLevel console_log_severity)
{
	if (log_on_file_enabled)
	{
		Logger::Instance().Add(std::make_unique<FileLogger>(file_log_severity, log_dir));
	}

	if (log_on_console_enabled)
	{
		Logger::Instance().Add(std::make_unique<ConsoleLogger>(console_log_severity));
	}
}

void Logger::Clear()
{
	//thread safe
	std::lock_guard<std::mutex> lock(mutex_);
	concrete_loggers_.clear();
}

void Logger::Add(std::unique_ptr<BaseLogger> logger)
{
	//thread safe
	std::lock_guard<std::mutex> lock(mutex_);
	concrete_loggers_.push_back(std::move(logger));
}

void Logger::Log(const SeverityLevel level, const LogContext& context, const char* format_message, ...)
{
	// initialize use of the variable argument array
	va_list va_args;
	va_start(va_args, format_message);
	std::string log_message = GenerateLogMessage(level, context, format_message, va_args);
	va_end(va_args);

	//thread safe
	std::lock_guard<std::mutex> lock(mutex_);

	std::for_each(
		concrete_loggers_.begin(),
		concrete_loggers_.end(),
		[&level, &log_message](auto& concrete_logger) {concrete_logger->Log(level, log_message.c_str()); });
}

std::string Logger::GenerateLogMessage(const SeverityLevel level, const LogContext& context, const char* format_message, va_list va_args)
{
	// acquire the size using a copy of the var arguments
	va_list va_args_temp;
	va_copy(va_args_temp, va_args);
	const int format_message_length = std::vsnprintf(nullptr, 0, format_message, va_args_temp);
	va_end(va_args_temp);

	std::vector<char> var_buffer(format_message_length + 1);  // Extra space for '\0'
	std::vsnprintf(var_buffer.data(), var_buffer.size(), format_message, va_args);

	// fill whole output message
	std::string result_message;
	std::string datetime = GetFormattedDateTime("%Y-%m-%d %H:%M:%S");
	std::string severity = SeverityLevelToString(level);
	std::string buffer_message = std::string(var_buffer.data(), format_message_length);

	if (context.line > 0)
	{
		const char* format = "%s\t[%s]\t%s\t(%s:%s:%d)";
		const int message_length = std::snprintf(nullptr, 0, format, datetime.c_str(), severity.c_str(), buffer_message.c_str(), context.file.c_str(), context.func.c_str(), context.line);
		std::vector<char> buffer(message_length + 1);  // Extra space for '\0'
		std::snprintf(buffer.data(), buffer.size(), format, datetime.c_str(), severity.c_str(), buffer_message.c_str(), context.file.c_str(), context.func.c_str(), context.line);
		result_message = std::string(buffer.data(), message_length);
	}
	else
	{
		const char* format = "%s\t[%s]\t%s";
		const int message_length = std::snprintf(nullptr, 0, format, datetime.c_str(), severity.c_str(), buffer_message.c_str());
		std::vector<char> buffer(message_length + 1);  // Extra space for '\0'
		std::snprintf(buffer.data(), buffer.size(), format, datetime.c_str(), severity.c_str(), buffer_message.c_str());
		result_message = std::string(buffer.data(), message_length);
	}
	return result_message;
}

}