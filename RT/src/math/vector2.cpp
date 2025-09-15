#include <cfloat>
#include "vector2.hpp"

void Vector2::set(float _x, float _y) {
	this->x = _x;
	this->y = _y;
}

Vector2 Vector2::operator+(const Vector2& v) const {
	return Vector2(x + v.x, y + v.y);
}

Vector2 Vector2::operator-(const Vector2& v) const {
	return Vector2(x - v.x, y - v.y);
}

Vector2 Vector2::operator*(float scalar) const {
	return Vector2(x * scalar, y * scalar);
}

Vector2 Vector2::operator/(float scalar) const {
	return Vector2(x / scalar, y / scalar);
}

float Vector2::dot(const Vector2& v) const {
	return x * v.x + y * v.y;
}

float Vector2::length() const {
	return std::sqrt(dot(*this));
}

Vector2 Vector2::normalize() const {
	float len = length();
	if (len <= FLT_EPSILON) return Vector2(0.f, 0.f);
		return (*this) / len;
}

std::ostream& operator<<(std::ostream& os, const Vector2& v) {
	return os << "(" << RED << v.x << RESET << ", " << GRN << v.y << RESET << ")";
}

// Для умножения скаляр * Vector2
Vector2 operator*(float scalar, const Vector2& v) {
	return v * scalar;
}
