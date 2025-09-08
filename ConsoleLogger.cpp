#include "ConsoleLogger.h"

namespace Trace
{

ConsoleLogger::ConsoleLogger(const SeverityLevel level, std::ostream& stream) :
	BaseLogger(level),
	stream_(stream)
{}

ConsoleLogger::~ConsoleLogger()
{}

void ConsoleLogger::Write(const char* message)
{
	stream_ << message << std::endl;
}

}