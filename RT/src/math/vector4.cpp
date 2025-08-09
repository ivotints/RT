#include <cmath>
#include <iostream>
#include "vector4.hpp"

Vector4::Vector4()
{
    this->setCoordinate(NAN, NAN, NAN, NAN);
}

Vector4::Vector4(float x_, float y_, float z_, float w_)
{
    this->setCoordinate(x_, y_, z_, w_);
}

Vector4::Vector4(const Vector4 &other)
{
    this->setCoordinate(other.x, other.y, other.z, other.w);
}

Vector4 &Vector4::operator=(const Vector4 &other) {
    if (this == &other)
        return *this;
    this->setCoordinate(other.x, other.y, other.z, other.w);
    return *this;
}

Vector4::~Vector4()
{}

void Vector4::setCoordinate(float x_, float y_, float z_, float w_) {
    this->x = x_;
    this->y = y_;
    this->z = z_;
    this->w = w_;
}

std::ostream &operator<<(std::ostream &out, const Vector4 &v4) {
    out << "x = " << v4.x << ", y = " << v4.y << ", z = " << v4.z << ", w = " << v4.w;
	return (out);
}