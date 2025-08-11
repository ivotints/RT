#include <iostream>
#include "face.hpp"
#include "ANSI_color_codes.hpp"

Face::Face()
{
    this->setVertex(NULL, NULL, NULL);
    this->setVectorNormal(NULL, NULL, NULL);
    this->setVertexTexture(NULL, NULL, NULL);
}

Face::Face(Vertex *v1, Vertex *v2, Vertex *v3, VectorNormal *vn1 = NULL, VectorNormal *vn2 = NULL, VectorNormal *vn3 = NULL, VertexTexture *vt1 = NULL, VertexTexture *vt2 = NULL, VertexTexture *vt3 = NULL)
{
    this->setVertex(v1, v2, v3);
    this->setVectorNormal(vn1, vn2, vn3);
    this->setVertexTexture(vt1, vt2, vt3);
}

Face::Face(Vertex *v_[3], VectorNormal *vn_[3] = NULL,  VertexTexture *vt_[3] = NULL)
{
    this->setVertex(v_);
    if (vn_)
        this->setVectorNormal(vn_);
    if (vt_)
        this->setVertexTexture(vt_);
}

Face::Face(Face &other)
{
    this->setVertex(other.v);
    this->setVertexTexture(other.vt);
    this->setVectorNormal(other.vn);
}

Face &Face::operator=(Face &other) {
    if (this == &other)
        return *this;
    this->setVertex(other.v);
    this->setVertexTexture(other.vt);
    this->setVectorNormal(other.vn);
    return *this;
}

Face::~Face()
{}

void Face::setVertex(Vertex *v1, Vertex *v2, Vertex *v3) {
    this->v[0] = v1;
    this->v[1] = v2;
    this->v[2] = v3;
}

void Face::setVertex(Vertex *v_[3]) {
    this->v[0] = v_[0];
    this->v[1] = v_[1];
    this->v[2] = v_[2];
}

void Face::setVertexTexture(VertexTexture *vt1, VertexTexture *vt2, VertexTexture *vt3) {
    this->vt[0] = vt1;
    this->vt[1] = vt2;
    this->vt[2] = vt3;
}

void Face::setVertexTexture(VertexTexture *vt_[3]) {
    this->vt[0] = vt_[0];
    this->vt[1] = vt_[1];
    this->vt[2] = vt_[2];
}

void Face::setVectorNormal(VectorNormal *vn1, VectorNormal *vn2, VectorNormal *vn3) {
    this->vn[0] = vn1;
    this->vn[1] = vn2;
    this->vn[2] = vn3;
}

void Face::setVectorNormal(VectorNormal *vn_[3]) {
    this->vn[0] = vn_[0];
    this->vn[1] = vn_[1];
    this->vn[2] = vn_[2];
}

std::ostream &operator<<(std::ostream &out, const Face &f) {
    out  << std::endl
        << GRN << " Vertex1: "          << f.v[0]   << ";" << RESET << std::endl
        << GRN << " VertexTexture1: "   << f.vt[0]  << ";" << RESET << std::endl
        << GRN << " VectorNormal1: "    << f.vn[0]  << ";" << RESET << std::endl
        << YEL << " Vertex2: "          << f.v[1]   << ";" << RESET << std::endl
        << YEL << " VertexTexture2: "   << f.vt[1]  << ";" << RESET << std::endl
        << YEL << " VectorNormal2: "    << f.vn[1]  << ";" << RESET << std::endl
        << MAG << " Vertex3: "          << f.v[2]   << ";" << RESET << std::endl
        << MAG << " VertexTexture3: "   << f.vt[2]  << ";" << RESET << std::endl
        << MAG << " VectorNormal3: "    << f.vn[2]  << ";" << RESET << std::endl;
	return (out);
}