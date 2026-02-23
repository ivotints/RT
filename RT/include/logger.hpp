#pragma once

#include <ctime>
#include <fstream>
#include <iostream>
#include <sstream>
#include "ANSI_color_codes.hpp"
#include "GLSL/ostream.hpp"
using namespace std;

#ifdef SSE4_1
	template <typename T>
	inline T& operator<<(T& out, const __m128& m) {
		std::string	color[4] = {RED, GRN, BLU, YEL};
		glsl::vec4 v = glsl::vec4(m);
		out << "(";
		for (int i = 0; i < 4; ++i) {
			out << color[i] << v[i];
			if (i < 3)
				out << RESET << ", ";
		}
		out << RESET << ")";
		return out;
	};
#endif

// template <typename T, int L>
// inline T& operator<<(T& out, const glsl::vec<L>& v) {
// 	std::string	color[4] = {RED, GRN, BLU, YEL};
// 	out << "(";
// 	for (int i = 0; i < L; ++i) {
// 		out << color[i] << v[i];
// 		if (i < L - 1)
// 			out << RESET << ", ";
// 	}
// 	out << RESET << ")";
// 	return out;
// };

// Enum to represent log levels
enum LogLevel { DEBUG = 0, INFO = 1, WARNING = 3, ERROR = 4, CRITICAL = 5 };

class Logger {
public:
	Logger() {}
	virtual ~Logger() {}

	// Logs a message with a given log level
	static void log(LogLevel level, const string& message)
	{
		#ifdef LOG_LEVEL
			if (level < static_cast<LogLevel>(LOG_LEVEL))
				return;
			// Get current timestamp
			time_t now = time(0);
			tm* timeinfo = localtime(&now);
			char timestamp[20];
			strftime(timestamp, sizeof(timestamp),
					"%Y-%m-%d %H:%M:%S", timeinfo);

			// Create log entry
			ostringstream logEntry;
			logEntry << "[" << timestamp << "] "
					<< levelToString(level) << ": "
					<< message
					<< endl;

			// Output to console
			if (level < ERROR)
				cout << logEntry.str();
			else
				cerr << logEntry.str();
		#endif
	}

	template <typename T>
	static void log(LogLevel level, const string& message, const T& detail)
	{
		#ifdef LOG_LEVEL
			if (level < static_cast<LogLevel>(LOG_LEVEL))
				return;
			// Get current timestamp
			time_t now = time(0);
			tm* timeinfo = localtime(&now);
			char timestamp[20];
			strftime(timestamp, sizeof(timestamp),
					"%Y-%m-%d %H:%M:%S", timeinfo);

			// Create log entry
			ostringstream logEntry;
			logEntry << "[" << timestamp << "] "
					<< levelToString(level) << ": "
					<< message << " - "
					<< detail << endl;

			// Output to console
			if (level < ERROR)
				cout << logEntry.str();
			else
				cerr << logEntry.str();
		#endif
	}

private:
	// Converts log level to a string for output
	static string levelToString(LogLevel level)
	{
		string str;
		switch (level) {
		case DEBUG:
			str = CYN;
			str.append("DEBUG");
			return str.append(RESET);
		case INFO:
			str = GRN;
			str.append("INFO");
			return str.append(RESET);
		case WARNING:
			str = YEL;
			str.append("WARNING");
			return str.append(RESET);
		case ERROR:
			str = RED;
			str.append("ERROR");
			return str.append(RESET);
		case CRITICAL:
			str = REDB;
			str.append("CRITICAL");
			return str.append(RESET);
		default:
			str = YELB;
			str.append("UNKNOWN");
			return str.append(RESET);
		}
	}
};
