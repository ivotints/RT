#pragma once
#include <cmath>
#include <string>

class Vertex
{
private:
public:
    float   x;
    float   y;
    float   z;
    float   w;
    Vertex();
    Vertex(float, float, float, float = NAN);
    Vertex(Vertex &);
    Vertex &operator=(Vertex &);
    virtual ~Vertex();

    void setCoordinate(float, float, float, float);
};

std::ostream &operator<<(std::ostream &, const Vertex &);