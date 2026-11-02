#pragma once

#include <ctime>
#include <fstream>
#include <iostream>
#include <sstream>
#include "ANSI_color_codes.hpp"

enum LogLevel
{
	DEBUG = 0,
	INFO = 1,
	WARNING = 3,
	ERROR = 4,
	CRITICAL = 5
};

class Logger
{
public:
	Logger() {}
	virtual ~Logger() {}


	template <typename... Args>
	static void log(LogLevel level, const std::string &message, const Args &...args)
	{
#ifdef LOG_LEVEL
		if (static_cast<int>(level) < LOG_LEVEL)
			return;

		// Get current timestamp
		char timestamp[20];
		time_t now = time(0);
		tm *timeinfo = localtime(&now);
		strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);

		// Create log entry
		std::ostringstream logEntry;
		logEntry << "\r" << CLEAR << "[" << timestamp << "] "
				 << levelToString(level) << ": "
				 << message;
		if constexpr (sizeof...(args) > 0)
		{
			((logEntry << " - " << args), ...);
		}
		logEntry << std::endl;

		// Output to console
		if (level < ERROR)
			std::cout << logEntry.str();
		else
			std::cerr << logEntry.str();
#endif
	}

private:
	// Converts log level to a string for output
	static std::string levelToString(LogLevel level)
	{
		switch (level)
		{
		case DEBUG:
			return std::string(CYN) + "DEBUG" + RESET;
		case INFO:
			return std::string(GRN) + "INFO" + RESET;
		case WARNING:
			return std::string(YEL) + "WARNING" + RESET;
		case ERROR:
			return std::string(RED) + "ERROR" + RESET;
		case CRITICAL:
			return std::string(REDB) + "CRITICAL" + RESET;
		default:
			return std::string(YELB) + "UNKNOWN" + RESET;
		}
	}
};
