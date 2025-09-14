#include <cstdio>
#include <vector>
#include <sstream>
#include "rt_parser.hpp"
#include "utils.hpp"
#include "logger.hpp"
#include "rt_parser_utils.hpp"

bool getCoord(Vector3& coord, std::stringstream& line_s) {
	std::vector<float> arr;
	if (!getN_T(arr, 3, line_s))
		return false;
	coord = Vector3(arr[0], arr[1], arr[2]);
	return true;
}

bool getVector3(Vector3& vec, std::stringstream& line_s) {
	std::vector<float> arr;
	if (!getN_T(arr, 3, line_s))
		return false;
	vec = Vector3(arr[0], arr[1], arr[2]);
	return true;
}

bool getBasis(Basis& basis, std::stringstream& line_s) {
	std::vector<float> arr;
	if (!getN_T(arr, 3, line_s))
		return false;
	basis = Basis(Vector3(arr[0], arr[1], arr[2]));
	return true;
}

bool getColor(RGBA8& color, std::stringstream& line_s) {
	std::string word;
	std::getline(line_s, word, ' ');
	trim(word);
	if (word.empty())
		return false;

	std::stringstream word_s(word);
	std::vector<int> arr;
	if (!getN_T(arr, 4, word_s)) {
		word_s.clear();
		word_s.seekg(0, std::ios::beg);
		arr.clear();
		if (!getN_T(arr, 3, word_s))
			return false;
		color = RGBA8(arr[0], arr[1], arr[2], 0xFF);
		return true;
	}
	color = RGBA8(arr[0], arr[1], arr[2], arr[3]);
	return true;
}

bool getMaterial(std::string& material, std::stringstream& line_s) {
	material = getWord(line_s);
	if (material.empty())
		return false;
	return true;
}
