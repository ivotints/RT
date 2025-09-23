#include "glsl.hpp"

namespace glsl {
	inline vec2& mat2::operator[](int idx) {
		return this->data_v[idx];
	}

	inline bool mat2::operator==(const mat2& other) const {
		return this->data_v[0] == other.data_v[0] &&
			this->data_v[1] == other.data_v[1];
	}

	inline bool mat2::operator!=(const mat2& other) const {
		return !(*this == other);
	}

	inline mat2& mat2::operator=(const mat2& other) {
		if (this == &other)
			return *this;
		this->data_v[0] = other.data_v[0];
		this->data_v[1] = other.data_v[1];
	}

	inline mat2 mat2::operator+(const mat2& other) const {
		return mat2(this->data_v[0] + other.data_v[0], this->data_v[1] + other.data_v[1]);
	}

	inline mat2 mat2::operator-(const mat2& other) const {
		return mat2(this->data_v[0] - other.data_v[0], this->data_v[1] - other.data_v[1]);
	}

	inline mat2 mat2::operator*(const mat2& other) const {
		mat2 m;
		m[0].x = this->data_v[0].x *  other.data_v[0].x + this->data_v[1].x *  other.data_v[0].y;
		m[1].x = this->data_v[0].x *  other.data_v[1].x + this->data_v[1].x *  other.data_v[1].y;
		m[0].y = this->data_v[0].y *  other.data_v[0].y + this->data_v[1].y *  other.data_v[0].y;
		m[1].y = this->data_v[0].y *  other.data_v[1].y + this->data_v[1].y *  other.data_v[1].y;
		return m;
	}

	inline mat2 mat2::operator/(const mat2& other) const {
		return mat2(this->data_v[0] / other.data_v[0], this->data_v[1] / other.data_v[1]);
	}

	inline mat2 mat2::operator+(const float scalar) const {
		return mat2(this->data_v[0] + scalar, this->data_v[1] + scalar);
	}

	inline mat2 mat2::operator-(const float scalar) const {
		return mat2(this->data_v[0] - scalar, this->data_v[1] - scalar);
	}

	inline mat2 mat2::operator*(const float scalar) const {
		return mat2(this->data_v[0] * scalar, this->data_v[1] * scalar);
	}

	inline mat2 mat2::operator/(const float scalar) const {
		return mat2(this->data_v[0] / scalar, this->data_v[1] / scalar);
	}

	inline vec2 mat2::operator*(const vec2& v) const {
		return vec2(this->data_v[0].x * v.x + this->data_v[1].x * v.y,
			this->data_v[0].y * v.x + this->data_v[1].y * v.y);
	}
};
