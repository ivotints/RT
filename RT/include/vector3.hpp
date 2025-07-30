#pragma once
#include <string>

class Vector3
{
private:
public:
    float x;
    float y;
    float z;

    Vector3();
    Vector3(float, float, float);
    Vector3(const Vector3 &);
    Vector3 &operator=(const Vector3 &);
    virtual ~Vector3();

    void setCoordinate(float, float, float);
};

std::ostream &operator<<(std::ostream &, const Vector3 &);