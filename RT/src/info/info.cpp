#include <cpuid.h>
#include <iostream>
#include "info.h"

void printSIMDInfo() {
	unsigned int eax, ebx, ecx, edx;

	if (__get_cpuid(1, &eax, &ebx, &ecx, &edx)) {
		if (ecx & bit_SSE4_1) {
			std::cout << GRN << "[INFO]" << RESET << " 🚀 Using AVX2 instructions" << std::endl;
		} else if (edx & bit_SSE) {
			std::cout << GRN << "[INFO]" << RESET << " ✈️ Using SSE4.1 instructions" << std::endl;
		} else {
			std::cout << GRN << "[INFO]" << RESET << " 🐢 No SSE4.1 or AVX2 support, using scalar code" << std::endl;
		}
    } else {
        std::cerr << "CPUID not supported!\n";
    }
}