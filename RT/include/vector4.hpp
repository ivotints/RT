#pragma once
#include "vector3.hpp"

class Vector4 : public Vector3
{
private:
public:
    float w;
    Vector4();
    Vector4(float, float, float, float);
    Vector4(const Vector4 &);
    Vector4 &operator=(const Vector4 &);
    virtual ~Vector4();

    void setCoordinate(float, float, float, float);
};

std::ostream &operator<<(std::ostream &, const Vector4 &);