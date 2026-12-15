#pragma once

#include "GLSL/types.hpp"

namespace glsl {
	template<>
	struct vec<2> {
		union {
			struct { float x, y; };
			struct { float r, g; };
			struct { float s, t; };
			float data[2];
	   	};

		inline static int length(){return 2;};
		// inline inline static int getMaxIndex(){return length() - 1;};

		inline vec();
		inline vec(float, float);
		inline vec(float [2]);
		inline vec(const vec2&);
		inline vec(float);
		inline vec(const vec3&);
		inline vec(const vec4&);

		inline float& operator[](int i) {
			return data[i];
		}

		inline const float& operator[](int i) const {
			return data[i];
		}

		inline bool operator==(const vec2& v) const {
			vec2 result = *this - v;
			return std::fabs(result.x) < FLT_EPSILON &&
			std::fabs(result.y) < FLT_EPSILON;
		};

		inline bool operator!=(const vec2& v) const {
			return !(*this == v);
		};

		inline vec2& operator=(const vec2& v) {
			this->x = v.x;
			this->y = v.y;
			return *this;
		}

		inline vec2 operator+(const vec2& v) const {
			return vec2(this->x + v.x, this->y + v.y);
		};

		inline vec2 operator-(const vec2& v) const {
			return vec2(this->x - v.x, this->y - v.y);
		};

		inline vec2 operator*(const vec2& v) const {
			return vec2(this->x / v.x, this->y / v.y);
		};

		inline vec2 operator/(const vec2& v) const {
			return vec2(this->x / v.x, this->y / v.y);
		};

		inline vec2 operator-() const {
			return vec2(-this->x, -this->y);
		};

		inline vec2 operator+(const float scalar) const {
			return vec2(this->x + scalar, this->y + scalar);
		};

		inline vec2 operator-(const float scalar) const {
			return vec2(this->x - scalar, this->y - scalar);
		};

		inline vec2 operator*(const float scalar) const {
			return vec2(this->x * scalar, this->y * scalar);
		};

		inline vec2 operator/(const float scalar) const {
			return vec2(this->x / scalar, this->y / scalar);
		};

		inline vec2 operator*(const mat2&) const;
	};
}
