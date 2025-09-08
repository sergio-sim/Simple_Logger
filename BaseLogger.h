#pragma once

#include "Utils.h"
#include <iostream>

namespace Trace
{
	/*
	* Interface for the base logger.
	*/
	class BaseLogger
	{
	public:
		BaseLogger(const SeverityLevel level);
		virtual ~BaseLogger();
		void Log(const SeverityLevel& level, const char* message);

	protected:
		virtual void Write(const char* message) = 0;

	protected:
		SeverityLevel level_;
	};
}

