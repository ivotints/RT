#include <cfloat>
#include "basis.hpp"
#include "GLSL/quaternion.hpp"
#include "ANSI_color_codes.hpp"

Basis::Basis() :
	coord(glsl::vec3 (0.f, 0.f, 0.f)),
	i(glsl::vec3 (1.f, 0.f, 0.f)),
	j(glsl::vec3 (0.f, 1.f, 0.f)),
	k(glsl::vec3 (0.f, 0.f, 1.f)),
	eye(coord),
	right(i),
	up(j),
	forward(k)
{}

Basis::Basis(float _x, float _y, float _z) :
	coord(glsl::vec3(_x, _y, _z)),
	i(glsl::vec3 (1.f, 0.f, 0.f)),
	j(glsl::vec3 (0.f, 1.f, 0.f)),
	k(glsl::vec3 (0.f, 0.f, 1.f)),
	eye(coord),
	right(i),
	up(j),
	forward(k)
{}

Basis::Basis(glsl::vec3& v) :
	coord(glsl::vec3 (0.f, 0.f, 0.f)),
	i(glsl::vec3 (1.f, 0.f, 0.f)),
	j(glsl::vec3 (0.f, 1.f, 0.f)),
	k(glsl::vec3 (0.f, 0.f, 1.f)),
	eye(coord),
	right(i),
	up(j),
	forward(k)
{
	this->CreateFromUp(v);
}

Basis::Basis(glsl::vec3 v) :
	coord(glsl::vec3 (0.f, 0.f, 0.f)),
	i(glsl::vec3 (1.f, 0.f, 0.f)),
	j(glsl::vec3 (0.f, 1.f, 0.f)),
	k(glsl::vec3 (0.f, 0.f, 1.f)),
	eye(coord),
	right(i),
	up(j),
	forward(k)
{
	this->CreateFromUp(v);
}

Basis::Basis(float _x, float _y, float _z, glsl::vec3& v) :
	coord(glsl::vec3(_x, _y, _z)),
	i(glsl::vec3 (1.f, 0.f, 0.f)),
	j(glsl::vec3 (0.f, 1.f, 0.f)),
	k(glsl::vec3 (0.f, 0.f, 1.f)),
	eye(coord),
	right(i),
	up(j),
	forward(k)
{
	this->CreateFromUp(v);
}

Basis::~Basis()
{}

Basis& Basis::operator=(const Basis& basis) {
	this->coord = basis.coord;
	this->i = basis.i;
	this->j = basis.j;
	this->k = basis.k;
	return *this;
}

// Объект: задаём вверх (ось j)
void Basis::CreateFromUp(const glsl::vec3& _up) {
	if (glsl::length(_up) < EPS_GEOM) {
		this->i = glsl::vec3(1.f, 0.f, 0.f);
		this->j = glsl::vec3(0.f, 1.f, 0.f);
		this->k = glsl::vec3(0.f, 0.f, 1.f);
		return;
	}

	glsl::vec3 jv = glsl::normalize(glsl::vec3(_up));

	// Выбираем хелпер, чтобы не был коллинеарен j
	glsl::vec3 helper = (std::fabs(jv.y) < 0.9f)
		? glsl::vec3(0.f, 1.f, 0.f)
		: glsl::vec3(1.f, 0.f, 0.f);

	glsl::vec3 iv = glsl::normalize(glsl::cross(helper, jv));
	glsl::vec3 kv = glsl::normalize(glsl::cross(jv, iv));

	this->i = iv;
	this->j = jv;
	this->k = kv;
}

// Камера: задаём forward (ось k)
void Basis::CreateFromForward(const glsl::vec3& _forward) {
	if (glsl::length(_forward) < EPS_GEOM) {
		this->i = glsl::vec3(1.f, 0.f, 0.f);
		this->j = glsl::vec3(0.f, 1.f, 0.f);
		this->k = glsl::vec3(0.f, 0.f, 1.f);
		return;
	}

	glsl::vec3 kv = glsl::normalize(glsl::vec3(_forward)); // камера смотрит вдоль +Z

	glsl::vec3 helper = (std::fabs(kv.y) < 0.9f)
		? glsl::vec3(0.f, 1.f, 0.f)
		: glsl::vec3(1.f, 0.f, 0.f);

	glsl::vec3 iv = glsl::normalize(glsl::cross(helper, kv));
	glsl::vec3 jv = glsl::normalize(glsl::cross(kv, iv));

	this->i = iv;
	this->j = jv;
	this->k = kv;
}

std::ostream&	operator<<(std::ostream& out, const Basis& basis) {
	out << YEL << "coord: " << basis.coord.x << ", " << basis.coord.y  << ", " << basis.coord.z << std::endl;
	out << RED << "i: " << basis.i.x << ", " << basis.i.y  << ", " << basis.i.z << std::endl;
	out << GRN << "j: " << basis.j.x << ", " << basis.j.y  << ", " << basis.j.z << std::endl;
	out << BLU << "k: " << basis.k.x << ", " << basis.k.y  << ", " << basis.k.z << RESET << std::endl;
	return (out);
}
