#include "rt_parser.hpp"

RT_Parser::RT_Parser(RT_File& _rt_file) : rt_file(_rt_file)
{}

RT_Parser::~RT_Parser()
{}

bool RT_Parser::read(std::string file_name) {
	(void)file_name;
	Object* p_object;
	p_object = new Object();
	rt_file.objects.push_back(p_object);
	return true;
}
