#include "BaseLogger.h"

namespace Trace
{

BaseLogger::BaseLogger(const SeverityLevel level) :
	level_(level)
{}

BaseLogger::~BaseLogger()
{}

void BaseLogger::Log(const SeverityLevel& level, const char* message)
{
	// Trace the message only if its severity level is compliant with the logger severity level
	if (level >= level_)
	{
		Write(message);
	}
}

}