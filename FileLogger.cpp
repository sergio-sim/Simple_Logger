
#include "FileLogger.h"

namespace Trace
{
	FileLogger::FileLogger(const SeverityLevel level, const std::filesystem::path& dir) :
		BaseLogger(level)
	{
		OpenFileStream(dir);
	}

	FileLogger::~FileLogger()
	{
		if (stream_.is_open())
		{
			stream_.close();
		}
	}

	void FileLogger::OpenFileStream(const std::filesystem::path& dir)
	{
		if (!std::filesystem::exists(dir))
		{
			std::filesystem::create_directory(dir);
		}

		const std::filesystem::path filename = GetFormattedDateTime("%Y_%m_%d.log");
		std::filesystem::path full_path = dir / filename;

		stream_.open(full_path.c_str(), std::ios::out | std::ios::app);
		if (!stream_.is_open())
		{
			std::cout << full_path << std::endl;
			throw(std::runtime_error("Logger: unable to open an output stream"));
		}
	}

	void FileLogger::Write(const char* message)
	{
		stream_ << message << std::endl;
		stream_.flush();
	}
}