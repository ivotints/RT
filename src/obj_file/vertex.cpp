#include <iostream>
#include "vertex.hpp"

Vertex::Vertex()
{}

Vertex::Vertex(float _x, float _y, float _z, float _w)
{
	this->setCoordinate(_x, _y, _z, _w);
}

Vertex::Vertex(const Vertex &other)
{
	this->xyzw.x = other.xyzw.x;
	this->xyzw.y = other.xyzw.y;
	this->xyzw.z = other.xyzw.z;
	this->xyzw.w = other.xyzw.w;
}

Vertex &Vertex::operator=(const Vertex &other) {
	if (this != &other) {
		this->xyzw.x = other.xyzw.x;
		this->xyzw.y = other.xyzw.y;
		this->xyzw.z = other.xyzw.z;
		this->xyzw.w = other.xyzw.w;
	}
	return *this;
}

Vertex::~Vertex() {
}

void Vertex::setCoordinate(float _x, float _y, float _z, float _w) {
	this->xyzw.x = _x;
	this->xyzw.y = _y;
	this->xyzw.z = _z;
	this->xyzw.w = _w;
}

std::ostream &operator<<(std::ostream &out, const Vertex &v)
{
	out << "x = " << v.xyzw.x << ", y = " << v.xyzw.y << ", z = " << v.xyzw.z << ", w = " << v.xyzw.w;
	return (out);
}
