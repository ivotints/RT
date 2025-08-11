#include <cmath>
#include <iostream>
#include "vector3.hpp"

Vector3::Vector3()
{}

Vector3::Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z)
{}

Vector3::Vector3(const Vector3 &other) : x(other.x), y(other.y), z(other.z)
{}

Vector3::~Vector3()
{}

void Vector3::setCoordinate(float _x, float _y, float _z) {
    this->x = _x;
    this->y = _y;
    this->z = _z;
}

Vector3 &Vector3::operator=(const Vector3 &other) {
    if (this == &other)
        return *this;
    this->setCoordinate(other.x, other.y, other.z);
    return *this;
}

std::ostream &operator<<(std::ostream &out, const Vector3 &v3) {
    out << "x = " << v3.x << ", y = " << v3.y << ", z = " << v3.z;
	return (out);
}