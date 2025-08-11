#pragma once
#include <cmath>
#include <string>

class Vertex
{
private:
public:
    float   x = NAN;
    float   y = NAN;;
    float   z = NAN;;
    float   w = NAN;;
    Vertex();
    Vertex(float, float, float, float = NAN);
    Vertex(const Vertex &);
    virtual ~Vertex();

    Vertex &operator=(const Vertex &);

    void setCoordinate(float, float, float, float);
};

std::ostream &operator<<(std::ostream &, const Vertex &);