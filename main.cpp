/* Enable/Disable log features */
//#define DISABLE_LOG
//#define DISABLE_CONTEXT

#include "Logger.h"

int main()
{
	std::filesystem::path output_log_dir{".\\logs"};
	const auto enable_console_log{true};
	const auto enable_file_log{true};
	const auto severity_level{ Trace::SeverityLevel::SL_DEBUG};

	int v_test = 5;

	/* Logger init */
	Trace::Logger::Instance().Initialize(
		output_log_dir,
		enable_file_log,
		enable_console_log,
		severity_level,
		severity_level);

	/* Logger usage */
	LOG_DBG("This is a debug log message: %s!!", "Hello");
	LOG_INFO("This is an info log message: %f", 3.14f);
	LOG_WARN("This is a warning log message: %d", v_test);
	LOG_ERROR("This is an error log message: (%d < %d)", v_test, v_test * v_test);
	LOG_FAIL("This is a failure log message: %u", 10);

	return 0;
}

