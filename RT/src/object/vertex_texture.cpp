#include <iostream>
#include "vertex_texture.hpp"

VertexTexture::VertexTexture()
{
    this->setCoordinate(NAN, 0.f, 0.f);
}

VertexTexture::VertexTexture(float u_, float v_, float w_)
{
    this->setCoordinate(u_, v_, w_);
}

VertexTexture::VertexTexture(VertexTexture &other)
{
    this->setCoordinate(other.u, other.v, other.w);
}

VertexTexture::VertexTexture(const VertexTexture &other)
{
    this->setCoordinate(other.u, other.v, other.w);
}

VertexTexture &VertexTexture::operator=(VertexTexture &other) {
    if (this == &other)
        return *this;
    this->setCoordinate(other.u, other.v, other.w);
    return *this;
}

// VertexTexture &VertexTexture::operator=(const VertexTexture &other) {
//     if (this == &other)
//         return *this;
//     this->setCoordinate(other.u, other.v, other.w);
//     return *this;
// }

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
