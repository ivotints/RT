#pragma once
#include <cmath>
#include <string>

class VectorNormal
{
private:
public:
    float   i = NAN;
    float   j = NAN;
    float   k = NAN;

    VectorNormal();
    VectorNormal(float, float, float);
    VectorNormal(const VectorNormal &);
    virtual ~VectorNormal();

    VectorNormal &operator=(const VectorNormal &);

    void setCoordinate(float, float, float);
};

std::ostream &operator<<(std::ostream &, const VectorNormal &);