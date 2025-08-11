#include <iostream>
#include "vertex.hpp"

Vertex::Vertex()
{}

Vertex::Vertex(float _x, float _y, float _z, float _w): x(_x), y(_y), z(_z), w(_w)
{}

Vertex::Vertex(const Vertex &other)
{
    this->x = other.x;
    this->y = other.y;
    this->z = other.z;
    this->w = other.w;
}

Vertex &Vertex::operator=(const Vertex &other) {
    if (this != &other) {
        this->x = other.x;
        this->y = other.y;
        this->z = other.z;
        this->w = other.w;
    }
    return *this;
}

Vertex::~Vertex() {
}

void Vertex::setCoordinate(float _x, float _y, float _z, float _w) {
    this->x = _x;
    this->y = _y;
    this->z = _z;
    this->w = _w;
}

std::ostream &operator<<(std::ostream &out, const Vertex &v)
{
	out << "x = " << v.x << ", y = " << v.y << ", z = " << v.z << ", w = " << v.w;
	return (out);
}
