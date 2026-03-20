#include <cpuid.h>
#include <iostream>
#include "info.hpp"
#include "logger.hpp"

void printSIMDInfo() {
	unsigned int eax, ebx, ecx, edx;

	if (__get_cpuid(1, &eax, &ebx, &ecx, &edx)) {
		if (ecx & bit_SSE4_1) {
			Logger::log(INFO, "✈️\tUsing SSE4.1 instructions");
		} else {
			Logger::log(INFO, "🐢\tNo SSE4.1 support, using scalar code");
		}
	} else {
		Logger::log(ERROR, "⛔\tCPUID not supported");
	}
}