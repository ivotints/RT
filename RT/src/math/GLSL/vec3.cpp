#include "glsl.hpp"

namespace glsl {
	inline float& vec3::operator[](int idx) {
		switch (idx)
		{
		case 0:
				return this->x;
			break;
		case 1:
				return this->y;
			break;
		case 2:
				return this->z;
			break;
		default:
				float nan = NAN;
				return nan;
			break;
		}
	}

	inline bool vec3::operator==(const vec3& other) const {
		return (std::fabs(this->x - other.x) < FLT_EPSILON) &&
			(std::fabs(this->y - other.y) < FLT_EPSILON)  &&
			(std::fabs(this->z - other.z) < FLT_EPSILON);
	}
	
	inline bool vec3::operator!=(const vec3& other) const {
		return !(*this == other);
	}
	
	inline vec3& vec3::operator=(const vec3& other) {
		if (this == &other)
			return *this;
		this->x = other.x;
		this->y = other.y;
		this->z = other.z;
	}
	
	inline vec3 vec3::operator+(const vec3& other) const {
		return vec3(this->x + other.x, this->y + other.y, this->z + other.z);
	}
	
	inline vec3 vec3::operator-(const vec3& other) const {
		return vec3(this->x - other.x, this->y - other.y, this->z - other.z);
	}
	
	inline vec3 vec3::operator-() const {
		return vec3(-this->x, -this->y, -this->z);
	}
	
	inline vec3 vec3::operator*(const float scalar) const {
		return vec3(this->x * scalar, this->y * scalar, this->z * scalar);
	}
	
	inline vec3 vec3::operator/(const float scalar) const {
		if (scalar < FLT_EPSILON)
			return vec3(NAN, NAN, NAN);
		return vec3(this->x / scalar, this->y / scalar, this->z / scalar);
	}
}
