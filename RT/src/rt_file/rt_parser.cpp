#include <cstdio>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "rt_parser.hpp"
#include "logger.hpp"
#include "camera.hpp"
#include "light.hpp"
#include "shape.hpp"

RT_Parser::RT_Parser(RT_File& _rt_file) : rt_file(_rt_file)
{
	this->map_str_f["C"] = &RT_Parser::createCamera;
	this->map_str_f["A"] = &RT_Parser::createAmbianceLight;
	this->map_str_f["L"] = &RT_Parser::createDirectLight;
	this->map_str_f["PL"] = &RT_Parser::createParallelLight;
}

RT_Parser::~RT_Parser()
{
	if (this->file.is_open())
		this->file.close();
}

bool RT_Parser::open(std::string file_name) {
	this->file.open(file_name);
	if (!this->file.is_open()) {
		Logger::log(ERROR, "Unable to open file", file_name.c_str());
		return false;
	}
	Logger::log(INFO, "Open file", file_name.c_str());
	return true;
}

bool RT_Parser::read() {
	std::string line, word;
	bool (* Func)(std::stringstream&, RT_Parser&);

	while (std::getline(this->file, line)) {
		Logger::log(DEBUG, "Line", line.c_str());
		std::replace(line.begin(), line.end(), '\a', ' ');
		std::replace(line.begin(), line.end(), '\b', ' ');
		std::replace(line.begin(), line.end(), '\t', ' ');
		std::replace(line.begin(), line.end(), '\v', ' ');
		std::replace(line.begin(), line.end(), '\f', ' ');
		
		std::stringstream line_s(line);
		std::getline(line_s, word, ' ');
		if (word.empty() || word == "#")
			continue;
		Func = this->map_str_f[word];
		if ( Func && Func(line_s, *this))
			Logger::log(DEBUG, "Object type", word.c_str());
		else {
			Logger::log(ERROR, "Object type not found", word.c_str());
			return false;
		}
	}
	return true;
}

std::vector<float> RT_Parser::getOneFlat(std::stringstream& line_s) {
	std::vector<float> arr;
	std::string word;
	std::stringstream word_s;
	float f;
	std::getline(line_s, word, ' ');
	if (word.empty())
		return arr;
	word_s << word;
	word_s >> f;
	if (!word_s.eof())
		return arr;
	arr.push_back(f);
	return arr;
}

std::vector<float> RT_Parser::getThreeFlat(std::stringstream& line_s) {
	std::vector<float> arr;
	std::string word;
	std::stringstream word_s;
	float f;
	std::getline(line_s, word, ',');
	if (word.empty())
		return arr;
	word_s << word;
	word_s >> f;
	if (!word_s.eof())
		return arr;
	arr.push_back(f);

	std::getline(line_s, word, ',');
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

bool RT_Parser::createCamera(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create camera object");
	Camera* p_element = new Camera();

	// get coordinates
	std::vector<float> arr = RT_Parser::getThreeFlat(line_s);
	if (arr.size() != 3) {
		delete p_element;
		return false;
	}
	std::copy(arr.begin(), arr.end(), p_element->coord.xyz);
	arr.clear();

	// get direction vector
	arr = RT_Parser::getThreeFlat(line_s);
	if (arr.size() != 3) {
		delete p_element;
		return false;
	}
	Vector3 v3(arr[0], arr[1], arr[2]);
	Basis tmp_basis(v3);
	p_element->basis = tmp_basis;
	arr.clear();

	arr = RT_Parser::getOneFlat(line_s);
	if (arr.size() != 1) {
		delete p_element;
		return false;
	}
	p_element->angle = arr[0];
	arr.clear();

	if (!line_s.eof()) {
		delete p_element;
		return false;
	}

	parser.rt_file.objects.push_back(p_element);
	return true;
}

bool RT_Parser::createAmbianceLight(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create ambiance light");
	(void)line_s;
	(void)parser;
	return true;
}

bool RT_Parser::createDirectLight(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create direct light");
	(void)line_s;
	(void)parser;
	return true;
}

bool RT_Parser::createParallelLight(std::stringstream& line_s, RT_Parser& parser) {
	Logger::log(DEBUG, "Create parallel light");
	(void)line_s;
	(void)parser;
	return true;
}
