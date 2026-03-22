#include "mesh.hpp"
#include "rt_parser.hpp"

// obj 0,0,0 0,1,0 1.5 path/to/file.obj
bool createObjMesh(std::vector<std::string> line, World& world) {
    Logger::log(DEBUG, "Create obj mesh");
    Mesh* mesh = new Mesh(world.objectCounters[SHAPES]); // what are counters?
    
    // Check that it has 4 arguments + identifier
    if (line.size() != 5) {
        Logger::log(LogLevel::ERROR, "Obj Mesh: Wrong number of arguments, expected 5: obj coord norm size path");
        delete mesh;
        return false;
    }

    if (!get3Floats(line[1], mesh->basis.coord)) {
        Logger::log(LogLevel::ERROR, "Obj Mesh: invalid coordinates");
        delete mesh;
        return false;
    }

    glsl::vec3 norm;
    if (!get3Floats(line[2], norm)) {
        Logger::log(LogLevel::ERROR, "Obj Mesh: invalid normal");
        delete mesh;
        return false;
    }
    
    float size;
    if (!getFloat(line[3], size)) {
        Logger::log(LogLevel::ERROR, "Obj Mesh: invalid size");
        delete mesh;
        return false;
    }

    mesh->filepath = line[4];
    
    // Load OBJ
    std::ifstream file(mesh->filepath);
    if (!file.is_open())
    {
        Logger::log(LogLevel::ERROR, "Failed to open OBJ file: " + mesh->filepath);
        delete mesh;
        return false;
    }

    std::string obj_line;
    std::vector<glsl::vec4> temp_vertices;
    std::vector<glsl::vec4> temp_normals;

    while (std::getline(file, obj_line))
    {
        std::istringstream iss(obj_line);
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
            std::string vertex1, vertex2, vertex3;
            iss >> vertex1 >> vertex2 >> vertex3;

            auto parseVertex = [&](const std::string& v) -> int {
                std::istringstream viss(v);
                std::string token;
                std::getline(viss, token, '/');
                return std::stoi(token) - 1; // OBJ indices start at 1
            };

            int v1 = parseVertex(vertex1);
            int v2 = parseVertex(vertex2);
            int v3 = parseVertex(vertex3);

            mesh->mesh.push_back(VectorI3(v1, v2, v3));
            
            // Not handling normals yet for faces... that's fine for simple obj.
        }
    }

    mesh->vertices = temp_vertices;
    mesh->normals = temp_normals;

    mesh->basis.CreateFromUp(glsl::vec4(norm, 0.f));
    mesh->basis.i = mesh->basis.i * size;
    mesh->basis.j = mesh->basis.j * size;
    mesh->basis.k = mesh->basis.k * size;

    mesh->transform();

    world.shapes.push_back(mesh);
    Logger::log(DEBUG, "Create obj mesh - OK");
    return true;
}
