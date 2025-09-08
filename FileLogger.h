#pragma once
#include <filesystem>
#include <fstream>

#include "BaseLogger.h"

namespace Trace
{
	/*
	* This class implements the log on file.
	*/
	class FileLogger : public BaseLogger
	{
	public:
		FileLogger(const SeverityLevel level, const std::filesystem::path& dir);
		virtual ~FileLogger();
	
	protected:
		void Write(const char* message) override;

	private:
		void OpenFileStream(const std::filesystem::path& dir);

		std::ofstream stream_;
	};
}
