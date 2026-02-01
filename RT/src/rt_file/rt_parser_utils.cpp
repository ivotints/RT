#include <cstdio>
#include <vector>
#include <sstream>
#include "rt_parser.hpp"
#include "utils.hpp"
#include "logger.hpp"
#include "rt_parser_utils.hpp"

bool getVector3(glsl::vec3& v3, std::stringstream& line_s) {
	std::vector<float> arr;
	if (!getN_T(arr, 3, line_s))
		return false;
	v3 = glsl::vec3(arr[0], arr[1], arr[2]);
	return true;
}

bool getVector4_Point(glsl::vec4& coord, std::stringstream& line_s) {
	std::vector<float> arr;
	if (!getN_T(arr, 3, line_s))
		return false;
	coord = glsl::vec4(arr[0], arr[1], arr[2], 1.f);
	return true;
}

bool getVector4_Direction(glsl::vec4& vec, std::stringstream& line_s) {
	std::vector<float> arr;
	if (!getN_T(arr, 3, line_s))
		return false;
	vec = glsl::vec4(arr[0], arr[1], arr[2], 0.f);
	return true;
}

bool getUpBasis(Basis& basis, std::stringstream& line_s) {
	std::vector<float> arr;
	if (!getN_T(arr, 3, line_s))
		return false;
	basis.CreateFromUp(glsl::vec4(arr[0], arr[1], arr[2], 0.f));
	return true;
}

// bool getForwardBasis(Basis& basis, std::stringstream& line_s) {
// 	std::vector<float> arr;  
// 	if (!getN_T(arr, 3, line_s))
// 		return false;
// 	basis.CreateFromForward(Vector4(arr[0], arr[1], arr[2], 0.f));
// 	return true;
// }

bool getColor(Color& color, std::stringstream& line_s) {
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
		color = Color(arr[0], arr[1], arr[2], 0xFF);
		return true;
	}
	color = Color(arr[0], arr[1], arr[2], arr[3]);
	return true;
}

bool getMaterial(std::string& material, std::stringstream& line_s) {
	material = getWord(line_s);
	if (material.empty())
		return false;
	return true;
}
