#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include "mesh.hpp"
#include "logger.hpp"

Mesh::Mesh(size_t& id_) : Shape(id_)
{
    this->type = ObjectType::MESH_OBJ;
}

Mesh::~Mesh()
{}

bool Mesh::loadOBJ(std::vector<Material*>* materials, std::map<std::string, size_t>* materialName2Idx)
{
    std::ifstream file(fileOBJ);
    if (!file.is_open())
    {
        Logger::log(LogLevel::ERROR, "Failed to open OBJ file: " + fileOBJ);
        return false;
    }
	std::filesystem::path objPath = fileOBJ;
	dir = objPath.parent_path();
	// dir += std::filesystem::path::preferred_separator;

    std::string line;
    std::vector<glsl::vec4> temp_vertices;
    std::vector<glsl::vec4> temp_normals;
	std::vector<glsl::vec4> temp_texture;

	std::map<std::string, int> elems = {
		{"v", 1},
		{"vn", 2},
		{"vt", 3},
		{"f", 4},
		{"mtllib", 5},
		{"usemtl", 6}
	};

    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

		float x, y, z, w;
		std::vector<size_t> faceV;
		std::vector<size_t> faceVT;
		std::vector<size_t> faceVN;
		std::string vertexStr, tmpStr;
				
		switch (elems[prefix])
		{
			case 1:
				w = 1.f;
				iss >> x >> y >> z >> w;
				temp_vertices.push_back(glsl::vec4(x, y, z, w));
				break;
			case 2:
				iss >> x >> y >> z;
				temp_normals.push_back(glsl::vec4(x, y, z, 0.0f));
				break;
			case 3:
				z = 0.f;
				iss >> x >> y >> z;
				temp_texture.push_back(glsl::vec4(x, y, z, 0.0f));
				break;
			case 4:
			{
				auto parseVertex = [&](const std::string& f) -> std::vector<int> {
					std::vector<int> vtn;
					std::istringstream viss(f);
					std::string token;
					std::getline(viss, token, '/');
					vtn.push_back(std::stoi(token) - 1);
					std::getline(viss, token, '/');
					if (!token.empty())
						vtn.push_back(std::stoi(token) - 1);
					std::getline(viss, token);
					if (!token.empty())
						vtn.push_back(std::stoi(token) - 1);
					return vtn;
				};

				// Read all vertex indices from the face
				while (iss >> vertexStr) {
					std::vector<int> vtn = parseVertex(vertexStr);
					faceV.push_back(vtn[0]);
					if (vtn.size() > 2) {
						faceVT.push_back(vtn[1]);
						faceVN.push_back(vtn[2]);
					} else 
						faceVN.push_back(vtn[1]);
				}

				// Triangulate using fan triangulation
				// For a polygon with vertices v0, v1, v2, ..., vN
				// Create triangles: (v0, v1, v2), (v0, v2, v3), ..., (v0, vN-1, vN)
				if (faceV.size() == 3) {
					this->mesh.push_back(VectorI3(faceV[0], faceV[1], faceV[2]));
					this->materialIndices.push_back(this->currentMaterilIdx);
					if (faceVT.size() > 0)
						this->mesh_t.push_back(VectorI3(faceVT[0], faceVT[1], faceVT[2]));
					this->mesh_n.push_back(VectorI3(faceVN[0], faceVN[1], faceVN[2]));
			 	} else {
					for (size_t i = 1; i + 1 < faceV.size(); ++i) {
						this->mesh.push_back(VectorI3(faceV[0], faceV[i], faceV[i + 1]));
						this->materialIndices.push_back(this->currentMaterilIdx);
						if (faceVT.size() > 0)
							this->mesh_t.push_back(VectorI3(faceVT[0], faceVT[i], faceVT[i + 1]));
						this->mesh_n.push_back(VectorI3(faceVN[0], faceVN[i], faceVN[i + 1]));
					}
				}
				break;
			}
			case 5:
				iss >> this->fileMTL;
				this->loadMTL(materials, materialName2Idx);
				break;
			case 6:
				{
					iss >> tmpStr;
					auto it = materialName2Idx->find(tmpStr);
					this->currentMaterilIdx = (it != materialName2Idx->end())
						? it->second
						: 0;
					break;
				}
			default:
				break;
		}

        /*if (prefix == "v")
        {
            float x, y, z;
            iss >> x >> y >> z;
            temp_vertices.push_back(glsl::vec4(x, y, z, 1.0f));
        }
        else if (prefix == "vn")
        {
            float x, y, z;
            iss >> x >> y >> z;
            temp_normals.push_back(glsl::vec4(x, y, z, 0.0f));
        }
		else if (prefix == "vt")
        {
            float x, y, z;
            iss >> x >> y >> z;
            temp_texture_coordinates.push_back(glsl::vec4(x, y, z, 0.0f));
        }
        else if (prefix == "f")
        {
            auto parseVertex = [&](const std::string& v) -> int {
                std::istringstream viss(v);
                std::string token;
                std::getline(viss, token, '/');
                return std::stoi(token) - 1; // OBJ indices start at 1
            };

            // Read all vertex indices from the face
            std::vector<int> faceIndices;
            std::string vertexStr;
            while (iss >> vertexStr) {
                faceIndices.push_back(parseVertex(vertexStr));
            }

            // Triangulate using fan triangulation
            // For a polygon with vertices v0, v1, v2, ..., vN
            // Create triangles: (v0, v1, v2), (v0, v2, v3), ..., (v0, vN-1, vN)
            if (faceIndices.size() >= 3) {
                for (size_t i = 1; i + 1 < faceIndices.size(); ++i) {
                    this->mesh.push_back(VectorI3(faceIndices[0], faceIndices[i], faceIndices[i + 1]));
                }
            }
        }*/
    }

    this->vertices = temp_vertices;
    this->normals = temp_normals;
	this->texture = temp_texture;

    return true;
}

bool Mesh::loadMTL(std::vector<Material*>* materials, std::map<std::string, size_t>* materialName2Idx)
{
    std::ifstream file = dir / fileMTL;
    if (!file.is_open())
    {
        Logger::log(LogLevel::ERROR, "Failed to open MTL file: " + fileMTL);
        return false;
    }

    std::string line;
	std::map<std::string, int> elems = {
		{"newmtl", 1},

		{"Ka", 2},
		{"Kd", 3},
		{"Ks", 4},
		{"Tf", 5},
		
		{"Ns", 6},
		{"Ni", 7},
		{"d", 8},
		
		{"illum", 9},
		
		{"map_Ka", 10},
		{"map_Kd", 11},
		{"map_Ks", 12},
		{"map_d", 13},
		
		{"bump", 14},
		{"map_Bump", 15},
	};

	NewMtl newMtl;
	float x, y, z, w;

	while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

		x = y = z = w =0.f;
		auto it = elems.find(prefix);
		if (it == elems.end())
			continue;

		switch (it->second)
		{
			case 1:
					if (!newMtl.name.empty()) {
						Material* newMaterial = new Material(newMtl);
						(*materialName2Idx)[newMtl.name] = materials->size();
						materials->push_back(newMaterial);
					}
					newMtl.reset();
					iss >> newMtl.name;
				break;
			case 2:
					iss >> x;
					if (!(iss >> y)) y = x;
					if (!(iss >> z)) z = x;
					newMtl.Ka = glsl::vec3 (x, y, z);
				break;
			case 3:
					iss >> x;
					if (!(iss >> y)) y = x;
					if (!(iss >> z)) z = x;
					newMtl.Kd = glsl::vec3 (x, y, z);
				break;
			case 4:
					iss >> x;
					if (!(iss >> y)) y = x;
					if (!(iss >> z)) z = x;
					newMtl.Ks = glsl::vec3 (x, y, z);
				break;
			case 5:
					iss >> x;
					if (!(iss >> y)) y = x;
					if (!(iss >> z)) z = x;
					newMtl.Tf = glsl::vec3 (x, y, z);
				break;
			case 6:
					iss >> newMtl.Ns;
				break;
			case 7:
					iss >> newMtl.Ni;
				break;
			case 8:
					iss >> newMtl.d;
				break;
			case 9:
					iss >> newMtl.illum;
				break;
			case 10:
					iss >> newMtl.map_Ka;
				break;
			case 11:
					iss >> newMtl.map_Kd;
				break;
			case 12:
					iss >> newMtl.map_Ks;
				break;
			case 13:
					iss >> newMtl.map_d;
				break;
			case 14:
					iss >> newMtl.bump;
				break;
			case 15:
					iss >> newMtl.map_Bump;
				break;
			default:
				break;
		}
	}

	if (!newMtl.name.empty()) {
		Material* newMaterial = new Material(newMtl);
		(*materialName2Idx)[newMtl.name] = materials->size();
		materials->push_back(newMaterial);
	}
	
	return true;
}

bool Mesh::build(shape_lib_element& sle)
{
    (void)sle;
    this->transform();
    return true;
}
