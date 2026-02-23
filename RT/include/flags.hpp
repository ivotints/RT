#pragma once

#include <cstdint>

// #if INTPTR_MAX == INT64_MAX
// 	typedef uint64_t flags_t;
// #else
// 	typedef uint32_t flags_t;
// #endif
typedef uint32_t flags_t;

class Flags
{
private:
	 flags_t flags = 0;
public:
	Flags();
	Flags(flags_t);
	~Flags();

	void setFlag(flags_t);
	void resetFlag(flags_t);
	bool isFlagSet(flags_t);
	bool toggleFlag(flags_t);
};
