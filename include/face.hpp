#pragma once
#include "vertex.hpp"
#include "vertex_texture.hpp"
#include "vector_normal.hpp"

class Face
{
private:
public:
	Vertex *v[3] = {nullptr, nullptr, nullptr};
	VertexTexture *vt[3] = {nullptr, nullptr, nullptr};
	VectorNormal *vn[3] = {nullptr, nullptr, nullptr};
	Face();
	Face(Vertex *, Vertex *, Vertex *, VectorNormal *, VectorNormal *, VectorNormal *, VertexTexture *, VertexTexture *, VertexTexture *);
	Face(Vertex *[3], VectorNormal *[3], VertexTexture *[3]);
	Face(Face &);
	virtual ~Face();

	Face &operator=(Face &);

	void setVertex(Vertex *, Vertex *, Vertex *);
	void setVertex(Vertex **);
	void setVertexTexture(VertexTexture *, VertexTexture *, VertexTexture *);
	void setVertexTexture(VertexTexture **);
	void setVectorNormal(VectorNormal *, VectorNormal *, VectorNormal *);
	void setVectorNormal(VectorNormal **);

	bool checkIntersection();
};

std::ostream &operator<<(std::ostream &, const Face &);
