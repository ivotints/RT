#include <iostream>
#include <fstream>
#include <sstream>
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

    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        if (prefix == "v")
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
        }
    }

    this->vertices = temp_vertices;
    this->normals = temp_normals;

    return true;
}

bool Mesh::build(shape_lib_element& sle)
{
    (void)sle;
    this->transform();
    return true;
}
