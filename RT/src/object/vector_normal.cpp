#include <iostream>
#include "vector_normal.hpp"

VectorNormal::VectorNormal()
{
    this->setCoordinate(NAN, NAN, NAN);
}

VectorNormal::VectorNormal(float i_, float j_, float k_)
{
    this->setCoordinate(i_, j_, k_);
}

VectorNormal::VectorNormal(VectorNormal &other)
{
    this->setCoordinate(other.i, other.j, other.k);
}

VectorNormal::VectorNormal(const VectorNormal &other)
{
    this->setCoordinate(other.i, other.j, other.k);
}

VectorNormal &VectorNormal::operator=(VectorNormal &other) {
    if (this == &other)
        return *this;
    this->setCoordinate(other.i, other.j, other.k);
    return *this;
}

// VectorNormal &VectorNormal::operator=(const VectorNormal &other) {
//     if (this == &other)
//         return *this;
//     this->setCoordinate(other.i, other.j, other.k);
//     return *this;
// }

VectorNormal::~VectorNormal()
{}

void VectorNormal::setCoordinate(float i_, float j_, float k_) {
    this->i = i_;
    this->j = j_;
    this->k = k_;
}

std::ostream &operator<<(std::ostream &out, const VectorNormal &vn) {
    out << "i = " << vn.i << ", j = " << vn.j << ", k = " << vn.k;
	return (out);
}