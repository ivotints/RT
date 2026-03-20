#include "utils.hpp"
#include <cmath>

std::string getWord(std::stringstream& str_s) {
	std::string word("");
	std::getline(str_s, word, ' ');
	trim(word);
	return word;
}

float getFloat(std::stringstream& str_s) {
	std::vector<float> arr;
	if (!getN_T(arr, 1, str_s))
		return (NAN);
	return arr[0];
}
