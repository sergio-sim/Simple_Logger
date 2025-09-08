#pragma once
#include <string>
#include <ctime>
#include <vector>

namespace Trace
{
	/*
	* The code context used in log messages.
	*/
	struct LogContext
	{
		LogContext(const char* file_ = "", const char* func_ = "", const int line_ = -1) :
			file(file_),
			func(func_),
			line(line_)
		{}

		const std::string file;
		const std::string func;
		const int line;
	};

	/*
	* The log categories.
	*/
	enum class SeverityLevel
	{
		SL_DEBUG,
		SL_INFO,
		SL_WARNING,
		SL_ERROR,
		SL_FAILURE
	};

	static std::string SeverityLevelToString(SeverityLevel severity)
	{
		switch (severity)
		{
		case SeverityLevel::SL_DEBUG:
			return "DEBUG";
		case SeverityLevel::SL_INFO:
			return "INFO";
		case SeverityLevel::SL_WARNING:
			return "WARN";
		case SeverityLevel::SL_ERROR:
			return "ERROR";
		case SeverityLevel::SL_FAILURE:
			return "FAIL";
		default:
			return "N/A";
		}
	}

	static std::string GetFormattedDateTime(const std::string& format)
	{
		// acquire the formatted datetime
		std::vector<char> buffer(20);
		time_t current_time = std::time(nullptr);
		tm calendar_time;
		localtime_s(&calendar_time, &current_time);
		std::strftime(buffer.data(), sizeof(buffer), format.c_str(), &calendar_time);

		return	std::string(buffer.begin(), buffer.end());
	}

}