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

bool Mesh::loadObj()
{
    std::ifstream file(filepath);
    if (!file.is_open())
    {
        Logger::log(LogLevel::ERROR, "Failed to open OBJ file: " + filepath);
        return false;
    }

    std::string line;
    std::vector<glsl::vec4> temp_vertices;
    std::vector<glsl::vec4> temp_normals;
	std::vector<glsl::vec4> temp_texture_coordinates;

	std::map<std::string, int> elems = {
		{"v", 1},
		{"vn", 2},
		{"vt", 3},
		{"f", 4},
		{"mtllib", 5},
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
		std::string vertexStr;
				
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
				temp_texture_coordinates.push_back(glsl::vec4(x, y, z, 0.0f));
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
					if (faceVT.size() > 0)
						this->mesh_t.push_back(VectorI3(faceVT[0], faceVT[1], faceVT[2]));
					this->mesh_n.push_back(VectorI3(faceVN[0], faceVN[1], faceVN[2]));
			 	} else {
					for (size_t i = 1; i + 1 < faceV.size(); ++i) {
						this->mesh.push_back(VectorI3(faceV[0], faceV[i], faceV[i + 1]));
						if (faceVT.size() > 0)
							this->mesh_t.push_back(VectorI3(faceVT[0], faceVT[i], faceVT[i + 1]));
						this->mesh_n.push_back(VectorI3(faceVN[0], faceVN[i], faceVN[i + 1]));
					}
				}
				break;
			}
			case 5:
				// TODO сделать парсинк mtllib файла
				break;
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
	this->texture_coordinates = temp_texture_coordinates;

    return true;
}

bool Mesh::build(shape_lib_element& sle)
{
    (void)sle;
    this->transform();
    return true;
}
