#pragma once
#include "BaseLogger.h"

namespace Trace
{
	/**
	* This class implements the log on console.
	*/
	class ConsoleLogger : public BaseLogger
	{
	public:
		ConsoleLogger(const SeverityLevel level, std::ostream& stream = std::cout);
		virtual ~ConsoleLogger();

	protected:
		void Write(const char* message) override;

	private:
		std::ostream& stream_;
	};
}

