#include "rt_parser.hpp"

// возвращает указатель на первый непроcчитанный символ или nullptr при ошибке
// Use std::from_chars(float) when available (GCC 11+), otherwise fallback to strtof.
#if defined(__GNUC__) && (__GNUC__ >= 11)
static const char* parseFloatPtr(const char* ptr, const char* end, float& out) {
	auto r = std::from_chars(ptr, end, out);

	if (r.ec != std::errc() || r.ptr == ptr)
		return nullptr;

	if (!std::isfinite(out))
		return nullptr;

	return r.ptr;
}
#else
static const char* parseFloatPtr(const char* ptr, const char* end, float &out) {
	size_t len = static_cast<size_t>(end - ptr);
	std::string s(ptr, len);
	char *endptr = nullptr;
	errno = 0;
	out = std::strtof(s.c_str(), &endptr);
	if (endptr == s.c_str() || errno == ERANGE) return nullptr;
	return ptr + (endptr - s.c_str());
}
#endif

bool getFloat(const std::string &token, float &out) {
	const char* begin = token.data();
	const char* end = begin + token.size();
	const char* p = parseFloatPtr(begin, end, out);
	if (!p || p != end) {
		Logger::log(LogLevel::ERROR, "Invalid float: " + token);
		return false;
	}
	return true;
}

bool get3Floats(const std::string &token, glsl::vec3 &out) {
	const char* ptr = token.c_str();
	const char* end = ptr + token.size();
	float x,y,z;
	const char* p = parseFloatPtr(ptr, end, x);
	if (!p || *p != ',') { Logger::log(LogLevel::ERROR, "Invalid vec3 format: " + token); return false; }
	p = parseFloatPtr(p+1, end, y);
	if (!p || *p != ',') { Logger::log(LogLevel::ERROR, "Invalid vec3 format: " + token); return false; }
	p = parseFloatPtr(p+1, end, z);
	if (!p || p != end) { Logger::log(LogLevel::ERROR, "Invalid vec3 format: " + token); return false; }
	out = glsl::vec3(x,y,z);
	return true;
}

static const char* parseUnsignedPtr(const char* ptr, const char* end, unsigned &out) {
	auto r = std::from_chars(ptr, end, out);
	if (r.ec != std::errc() || r.ptr == ptr) return nullptr; // не прочитано или ошибка
	return r.ptr;
}

#if defined(__GNUC__) && (__GNUC__ >= 11)
static const char* parseSize_tPtr(const char* ptr, const char* end, size_t& out) {
	auto r = std::from_chars(ptr, end, out);

	if (r.ec != std::errc() || r.ptr == ptr)
		return nullptr;

	if (!std::isfinite(out))
		return nullptr;

	return r.ptr;
}
#else
static const char* parseSize_tPtr(const char* ptr, const char* end, size_t &out) {
	size_t len = static_cast<size_t>(end - ptr);
	std::string s(ptr, len);
	char *endptr = nullptr;
	errno = 0;
	out = std::strtof(s.c_str(), &endptr);
	if (endptr == s.c_str() || errno == ERANGE) return nullptr;
	return ptr + (endptr - s.c_str());
}
#endif

bool getSize_t(const std::string &token, size_t &out) {
	const char* begin = token.data();
	const char* end = begin + token.size();
	const char* p = parseSize_tPtr(begin, end, out);
	if (!p || p != end) {
		Logger::log(LogLevel::ERROR, "Invalid size_t: " + token);
		return false;
	}
	return true;
}

#if defined(__GNUC__) && (__GNUC__ >= 11)
static const char* parseIntPtr(const char* ptr, const char* end, int& out) {
	auto r = std::from_chars(ptr, end, out);

	if (r.ec != std::errc() || r.ptr == ptr)
		return nullptr;

	if (!std::isfinite(out))
		return nullptr;

	return r.ptr;
}
#else
static const char* parseIntPtr(const char* ptr, const char* end, int &out) {
	size_t len = static_cast<size_t>(end - ptr);
	std::string s(ptr, len);
	char *endptr = nullptr;
	errno = 0;
	out = std::strtof(s.c_str(), &endptr);
	if (endptr == s.c_str() || errno == ERANGE) return nullptr;
	return ptr + (endptr - s.c_str());
}
#endif

bool getInt(const std::string &token, int &out) {
	const char* begin = token.data();
	const char* end = begin + token.size();
	const char* p = parseIntPtr(begin, end, out);
	if (!p || p != end) {
		Logger::log(LogLevel::ERROR, "Invalid int: " + token);
		return false;
	}
	return true;
}

bool get_Color(const std::string &token, _Color &out) {
	const char *ptr = token.c_str();
	const char *end = ptr + token.size();
	unsigned r, g, b;

	const char *p = parseUnsignedPtr(ptr, end, r);
	// if (!p || *p != ',') { Logger::log(LogLevel::ERROR, "Invalid Color format: " + token); return false; }
	if (!p || *p != ',')
		return false;
	p = parseUnsignedPtr(p+1, end, g);
	// if (!p || *p != ',') { Logger::log(LogLevel::ERROR, "Invalid Color format: " + token); return false; }
	if (!p || *p != ',')
		return false;
	p = parseUnsignedPtr(p+1, end, b);
	// if (!p || p != end) { Logger::log(LogLevel::ERROR, "Invalid Color format: " + token); return false; }
	if (!p || p != end)
		return false;

	if (r > 255U || g > 255U || b > 255U) {
		Logger::log(LogLevel::ERROR, "Color component out of range: " + token);
		return false;
	}

	out.r = static_cast<uint8_t>(r);
	out.g = static_cast<uint8_t>(g);
	out.b = static_cast<uint8_t>(b);
	out.a = 255;
	return true;
}