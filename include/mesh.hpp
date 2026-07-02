#pragma once

#include <string>
#include <filesystem>
#include "shape.hpp"

class Mesh : public Shape
{
private:
public:
	std::filesystem::path dir;
	std::string fileOBJ;
	std::string fileMTL;
	size_t currentMaterilIdx = 0;

	Mesh(size_t& id_);
	virtual ~Mesh();

	bool build(shape_lib_element& sle) override;
	bool loadOBJ(std::vector<Material*>* materials, std::map<std::string, size_t>* materialName2Idx);
	bool loadMTL(std::vector<Material*>* materials, std::map<std::string, size_t>* materialName2Idx);
};
