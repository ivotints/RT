#include <iostream>
#include "vector_normal.hpp"

VectorNormal::VectorNormal()
{}

VectorNormal::VectorNormal(float _i, float _j, float _k): i(_i), j(_j), k(_k)
{}

VectorNormal::VectorNormal(const VectorNormal &other)
{
    this->i = other.i;
    this->j = other.j;
    this->k = other.k;
}

VectorNormal &VectorNormal::operator=(const VectorNormal &other) {
    if (this != &other) {
        this->i = other.i;
        this->j = other.j;
        this->k = other.k;
    }
    return *this;
}
VectorNormal::~VectorNormal()
{}

void VectorNormal::setCoordinate(float _i, float _j, float _k) {
    this->i = _i;
    this->j = _j;
    this->k = _k;
}

std::ostream &operator<<(std::ostream &out, const VectorNormal &vn) {
    out << "i = " << vn.i << ", j = " << vn.j << ", k = " << vn.k;
	return (out);
}