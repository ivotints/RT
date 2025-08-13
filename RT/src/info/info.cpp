#include <cpuid.h>
#include <iostream>
#include "info.hpp"
#include "logger.hpp"

void printSIMDInfo() {
	unsigned int eax, ebx, ecx, edx;

	if (__get_cpuid(1, &eax, &ebx, &ecx, &edx)) {
		if (ebx & bit_AVX2) {
			Logger::log(INFO, "🚀 Using AVX2 instructions");
		} else if (ecx & bit_SSE4_1) {
			Logger::log(INFO, "✈️ Using SSE4.1 instructions");
		} else {
			Logger::log(INFO, "🐢 No SSE4.1 or AVX2 support, using scalar code");
		}
	} else {
		Logger::log(ERROR, "⛔ CPUID not supported");
	}
}