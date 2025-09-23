#include "glsl.hpp"

namespace glsl {
	inline float& vec2::operator[](int idx) {
		switch (idx)
		{
		case 0:
				return this->x;
			break;
		case 1:
				return this->y;
			break;
		default:
				return this->y;
			break;
		}
	}

	inline bool vec2::operator==(const vec2& other) const {
		return std::fabs(this->x - other.x) < FLT_EPSILON &&
			std::fabs(this->y - other.y) < FLT_EPSILON;
	}

	inline bool vec2::operator!=(const vec2& other) const {
			return !(*this == other);
	}

	inline vec2& vec2::operator=(const vec2& other) {
		if (this == &other)
			return *this;
		this->x = other.x;
		this->y = other.y;
	}

	inline vec2 vec2::operator+(const vec2& other) const {
		return vec2(this->x + other.x, this->y + other.y);
	}

	inline vec2 vec2::operator-(const vec2& other) const {
		return vec2(this->x - other.x, this->y - other.y);
	}

	inline vec2 vec2::operator*(const vec2& other) const {
		return vec2(this->x * other.x, this->y * other.y);
	}

	inline vec2 vec2::operator/(const vec2& other) const {
		return vec2(this->x / other.x, this->y / other.y);
	}

	inline vec2 vec2::operator+(const float scalar) const {
		return vec2(this->x + scalar, this->y + scalar);
	}

	inline vec2 vec2::operator-(const float scalar) const {
		return vec2(this->x - scalar, this->y - scalar);
	}

	inline vec2 vec2::operator*(const float scalar) const {
		return vec2(this->x * scalar, this->y * scalar);
	}

	inline vec2 vec2::operator/(const float scalar) const {
		return vec2(this->x / scalar, this->y / scalar);
	}
	
	inline vec2 vec2::operator-() const {
		return vec2(-this->x, -this->y);
	}

	inline vec2 vec2::operator*(const mat2 m) const {
		return vec2(dot(*this, m.data_v[0]), dot(*this, m.data_v[1]));
	}
}
