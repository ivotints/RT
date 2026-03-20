#pragma once

#include <vector>
#include <sstream>
#include "GLSL/glsl.hpp"
#include "vector_i.hpp"

// string.cpp
void space(std::string&);
void trim(std::string&);

// stringstream.cpp
std::string getWord(std::stringstream&);
float getFloat(std::stringstream&);

template<typename T>
bool getN_T(std::vector<T>& arr, int n, std::stringstream& line_s) {
	if (n <= 0)
		return false;

	T value;
	std::string word;
	std::stringstream word_s;

	for(int i = 1; i < n; ++i) {
		word.erase();
		std::getline(line_s, word, ',');
		trim(word);
		if (word.empty())
			return false;
		word_s.clear();
		word_s << word;
		word_s >> value;
		if (!word_s.eof())
			return false;
		arr.push_back(value);
	}

	word.erase();
	std::getline(line_s, word, ' ');
	trim(word);
	if (word.empty())
		return false;
	word_s.clear();
	word_s << word;
	word_s >> value;
	if (!word_s.eof()) {
		arr.clear();
		return false;
	}
	arr.push_back(value);
	return true;
}

template <typename T>
void deleteVElements(T& vector) {
	typename T::iterator it = vector.begin();
	for (; it != vector.end(); ++it) {
		delete *it;
	}
	vector.clear();
}

template <typename T>
void deleteMElements(T& map) {
	typename T::iterator it = map.begin();
	for (; it != map.end(); ++it) {
		delete it->second;
	}
	map.clear();
}

// coords.cpp
void vec_vec4_transform(glsl::mat4&, std::vector<glsl::vec4>&, std::vector<glsl::vec4>&);
void getScreenCoords(std::vector<glsl::vec4>&, std::vector<VectorI4>&);
