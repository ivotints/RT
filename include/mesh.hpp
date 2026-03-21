#pragma once

#include "shape.hpp"
#include <string>

class Mesh : public Shape
{
private:
public:
	std::string filepath;

	Mesh(size_t& id_);
	virtual ~Mesh();

	bool build(shape_lib_element& sle) override;
	bool loadObj();
};
