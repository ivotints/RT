#include "utils.hpp"

std::vector<float> getOneFlat(std::stringstream& line_s) {
	std::vector<float> arr;
	std::string word;
	std::stringstream word_s;
	float f;
	std::getline(line_s, word, ' ');
	trim(word);
	if (word.empty())
		return arr;
	word_s << word;
	word_s >> f;
	if (!word_s.eof())
		return arr;
	arr.push_back(f);
	return arr;
}

std::vector<float> getThreeFlat(std::stringstream& line_s) {
	std::vector<float> arr;
	std::string word;
	std::stringstream word_s;
	float f;
	std::getline(line_s, word, ',');
	trim(word);
	if (word.empty())
		return arr;
	word_s << word;
	word_s >> f;
	if (!word_s.eof())
		return arr;
	arr.push_back(f);

	std::getline(line_s, word, ',');
	trim(word);
	if (word.empty())
		return arr;
	word_s.clear();
	word_s << word;
	word_s >> f;
	if (!word_s.eof()) {
		arr.clear();
		return arr;
	}
	arr.push_back(f);

	std::getline(line_s, word, ' ');
	trim(word);
	if (word.empty())
		return arr;
	word_s.clear();
	word_s << word;
	word_s >> f;
	if (!word_s.eof()) {
		arr.clear();
		return arr;
	}
	arr.push_back(f);
	return arr;
}