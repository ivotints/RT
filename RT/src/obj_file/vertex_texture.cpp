#include <iostream>
#include "vertex_texture.hpp"

VertexTexture::VertexTexture()
{}

VertexTexture::VertexTexture(float _u, float _v, float _w): u(_u), v(_v), w(_w)
{}

VertexTexture::VertexTexture(const VertexTexture &other)
{
    this->u = other.u;
    this->v = other.v;
    this->w = other.w;
}

VertexTexture &VertexTexture::operator=(const VertexTexture &other) {
    if (this != &other) {
        this->u = other.u;
        this->v = other.v;
        this->w = other.w;
    }
    return *this;
}

VertexTexture::~VertexTexture()
{}

void VertexTexture::setCoordinate(float u_, float v_, float w_) {
    this->u = u_;
    this->v = v_;
    this->w = w_;
}

std::ostream &operator<<(std::ostream &out, const VertexTexture &vt)
{
	out << "u = " << vt.u << ", v = " << vt.v << ", w = " << vt.w;
	return (out);
}
