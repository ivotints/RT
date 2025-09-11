#include "utils.hpp"
#include <cmath>

bool checkEOF(std::stringstream& str_s) {
	(void)str_s;
	return true;
}

float getFlat(std::stringstream& str_s) {
	std::vector<float> arr;
	if (!getN_T(arr, 1, str_s))
		return (NAN);
	return arr[0];
}
