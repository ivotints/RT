#include "process.hpp"

void processData(int* data, int size) {
	for (int i = 0; i < size; ++i)
		data[i] *= 2;
}
