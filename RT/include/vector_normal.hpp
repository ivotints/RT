#pragma once
#include <cmath>
#include <string>

class VectorNormal
{
private:
public:
    float   i;
    float   j;
    float   k;

    VectorNormal();
    VectorNormal(float, float, float);
    VectorNormal(VectorNormal &);
    VectorNormal(const VectorNormal &);
    VectorNormal &operator=(VectorNormal &);
    // VectorNormal &operator=(const VectorNormal &);
    virtual ~VectorNormal();

    void setCoordinate(float, float, float);
};

std::ostream &operator<<(std::ostream &, const VectorNormal &);