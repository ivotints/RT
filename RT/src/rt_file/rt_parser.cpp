#include <cstdio>
#include <fstream>
#include <sstream>
#include "rt_parser.hpp"
#include "logger.hpp"

RT_Parser::RT_Parser(RT_File& _rt_file) : rt_file(_rt_file)
{
	this->map_str_f["C"] = &camera;
	this->map_str_f["A"] = &camera;
	this->map_str_f["L"] = &camera;
}

RT_Parser::~RT_Parser()
{
	if (this->file.is_open())
		this->file.close();
}

bool RT_Parser::open(std::string file_name) {
	this->file.open(file_name);
	if (this->file.is_open()) {
		Logger::log(ERROR, "Unable to open file", file_name.c_str());
		return false;
	}
	Logger::log(INFO, "Open file", file_name.c_str());
	return true;
}

bool RT_Parser::read() {
	std::string line, str, word;
	bool (* Func)(std::string);
 
	std::cout << "is_open=" << file.is_open()
          << " eof=" << file.eof()
          << " fail=" << file.fail()
          << " bad=" << file.bad()
          << " tellg=" << file.tellg() << std::endl;

	if (this->file.eof()) {
		Logger::log(ERROR, "EOF already reached", line.c_str());
		return false;
	}

	if (this->file.fail()) {
		Logger::log(INFO, "Stream in fail state", line.c_str());
		this->file.clear();   // сброс флагов
	}

	if (this->file.fail()) {
		Logger::log(INFO, "Stream in fail state", line.c_str());
		this->file.clear();   // сброс флагов
	}

	while (std::getline(this->file, line)) {
		Logger::log(DEBUG, "Line", line.c_str());
		str = line;
		std::stringstream line_s(line);
		std::getline(line_s, word, ' ');
		Func = this->map_str_f[word];
		if ( Func && Func(str))
			Logger::log(DEBUG, "Object type", word.c_str());
		else {
			Logger::log(ERROR, "Object type not found", word.c_str());
			return false;
		}
	}
	if (this->file.fail()) {
		Logger::log(INFO, "Stream in fail state", line.c_str());
		this->file.clear();   // сброс флагов
	}
	return true;
}

bool RT_Parser::camera(std::string str) {
	Logger::log(DEBUG, "Create camera object.");
	(void)str;
	return true;
}
