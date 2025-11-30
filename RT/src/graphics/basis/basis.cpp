#include <cfloat>
#include "basis.hpp"
#include "quaternion.hpp"
#include "ANSI_color_codes.hpp"

Basis::Basis()
{}

Basis::Basis(float _x, float _y, float _z) :
	coord(glsl::vec4(_x, _y, _z, 1.f))
{}

Basis::Basis(glsl::vec4& v)
{
	this->CreateFromUp(v);
}

Basis::Basis(glsl::vec4 v)
{
	this->CreateFromUp(v);
}

Basis::Basis(float _x, float _y, float _z, glsl::vec4& v) :
	coord(glsl::vec4(_x, _y, _z, 1.f))
{
	this->CreateFromUp(v);
}

Basis::~Basis()
{}

// Объект: задаём вверх (ось j)
void Basis::CreateFromUp(const glsl::vec4& up) {
	if (glsl::length(up) < FLT_EPSILON) {
		this->i = glsl::vec4(1.f, 0.f, 0.f, 0.f);
		this->j = glsl::vec4(0.f, 1.f, 0.f, 0.f);
		this->k = glsl::vec4(0.f, 0.f, 1.f, 0.f);
		return;
	}

	glsl::vec3 jv = glsl::normalize(glsl::vec3(up));

	// Выбираем хелпер, чтобы не был коллинеарен j
	glsl::vec3 helper = (std::fabs(jv.y) < 0.9f)
		? glsl::vec3(0.f, 1.f, 0.f)
		: glsl::vec3(1.f, 0.f, 0.f);

	glsl::vec3 iv = glsl::normalize(glsl::cross(helper, jv));
	glsl::vec3 kv = glsl::normalize(glsl::cross(jv, iv));

	this->i = glsl::vec4(iv, 0.f);
	this->j = glsl::vec4(jv, 0.f);
	this->k = glsl::vec4(kv, 0.f);
}

// Камера: задаём forward (ось k)
void Basis::CreateFromForward(const glsl::vec4& forward) {
	if (glsl::length(forward) < FLT_EPSILON) {
		this->i = glsl::vec4(1.f, 0.f, 0.f, 0.f);
		this->j = glsl::vec4(0.f, 1.f, 0.f, 0.f);
		this->k = glsl::vec4(0.f, 0.f, 1.f, 0.f);
		return;
	}

	glsl::vec3 kv = glsl::normalize(glsl::vec3(forward)); // камера смотрит вдоль +Z

	glsl::vec3 helper = (std::fabs(kv.y) < 0.9f)
		? glsl::vec3(0.f, 1.f, 0.f)
		: glsl::vec3(1.f, 0.f, 0.f);

	glsl::vec3 iv = glsl::normalize(glsl::cross(helper, kv));
	glsl::vec3 jv = glsl::normalize(glsl::cross(kv, iv));

	this->i = glsl::vec4(iv, 0.f);
	this->j = glsl::vec4(jv, 0.f);
	this->k = glsl::vec4(kv, 0.f);
}

std::ostream&	operator<<(std::ostream& out, const Basis& basis) {
	out << "Basis:" << std::endl;
	out << RED << "i: " << basis.i.x << ", " << basis.i.y  << ", " << basis.i.z << std::endl;
	out << GRN << "j: " << basis.i.x << ", " << basis.i.y  << ", " << basis.i.z << std::endl;
	out << BLU << "k: " << basis.i.x << ", " << basis.i.y  << ", " << basis.i.z << RESET << std::endl;
	return (out);
}
