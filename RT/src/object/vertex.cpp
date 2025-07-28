#include <iostream>
#include "vertex.hpp"

Vertex::Vertex()
{
    this->setCoordinate(NAN, NAN, NAN, NAN);
}

Vertex::Vertex(float _x, float _y, float _z, float _w)
{
    this->setCoordinate(_x, _y, _z, _w);
}

Vertex::Vertex(Vertex &other)
{
    this->setCoordinate(other.x, other.y, other.z, other.w);
}

Vertex::Vertex(const Vertex &other)
{
    this->setCoordinate(other.x, other.y, other.z, other.w);
}

Vertex &Vertex::operator=(Vertex &other) {
    if (this == &other)
        return *this;
    this->setCoordinate(other.x, other.y, other.z, other.w);
    return *this;
}

Vertex &Vertex::operator=(const Vertex &other) {
    if (this == &other)
        return *this;
    this->setCoordinate(other.x, other.y, other.z, other.w);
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
