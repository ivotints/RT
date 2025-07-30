#pragma once
#include "vertex.hpp"
#include "vertex_texture.hpp"
#include "vector_normal.hpp"

class Face
{
private:
public:
    Vertex *v[3] = {NULL, NULL, NULL};
    VertexTexture *vt[3] = {NULL, NULL, NULL};
    VectorNormal *vn[3] = {NULL, NULL, NULL};
    Face();
    Face(Vertex *, Vertex *, Vertex *);
    Face(Vertex *[3]);
    Face(Vertex *, VertexTexture *, Vertex *, VertexTexture *, Vertex *, VertexTexture *);
    Face(Vertex *[3], VertexTexture *[3]);
    Face(Vertex *, VectorNormal *, Vertex *, VectorNormal *, Vertex *, VectorNormal *);
    Face(Vertex *[3], VectorNormal *[3]);
    Face(Vertex *, VertexTexture *, VectorNormal *, Vertex *, VertexTexture *, VectorNormal *, Vertex *, VertexTexture *, VectorNormal *);
    Face(Vertex *[3], VertexTexture *[3], VectorNormal *[3]);
    Face(Face &);
    Face(const Face &);
    Face &operator=(Face &);
    Face &operator=(const Face &);
    virtual ~Face();

    void setVertex(Vertex *, Vertex *, Vertex *);
    void setVertex(Vertex **);
    void setVertexTexture(VertexTexture *, VertexTexture *, VertexTexture *);
    void setVertexTexture(VertexTexture **);
    void setVectorNormal(VectorNormal *, VectorNormal *, VectorNormal *);
    void setVectorNormal(VectorNormal **);

    bool checkIntersection();
};

std::ostream &operator<<(std::ostream &, const Face &);
