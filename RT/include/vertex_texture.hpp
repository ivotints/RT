#pragma once
#include <cmath>
#include <string>

class VertexTexture
{
private:
public:
    float   u;
    float   v;
    float   w;

    VertexTexture();
    VertexTexture(float, float = 0.f, float = 0.f);
    VertexTexture(VertexTexture &);
    VertexTexture(const VertexTexture &);
    VertexTexture &operator=(VertexTexture &);
    // VertexTexture &operator=(const VertexTexture &);
    virtual ~VertexTexture();

    void setCoordinate(float, float, float);
};

std::ostream &operator<<(std::ostream &, const VertexTexture &);