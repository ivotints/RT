#pragma once

#include "GLSL/types.hpp"
#include "GLSL/vec2.hpp"

namespace glsl {
	template<>
	struct vec<3> {
		union {
			struct { float x, y, z; };
			struct { float r, g, b; };
			struct { float s, t, p; };
			float data[3];
		};

		inline static int length(){return 3;};
		// inline inline static int getMaxIndex(){return length() - 1;};

		inline vec();
		inline vec(float, float, float);
		inline vec(float [3]);
		inline vec(const vec3&);
		inline vec(float);
		inline vec(const vec2&, float);
		inline vec(float, const vec2&);
		inline vec(const vec4&);

		inline float& operator[](int i) {
			return data[i];
		}

		inline const float& operator[](int i) const {
			return data[i];
		}

		inline bool operator==(const vec3& v) const {
			vec3 result = *this - v;
			return std::fabs(result.x) < FLT_EPSILON &&
			std::fabs(result.y) < FLT_EPSILON  &&
			std::fabs(result.z) < FLT_EPSILON;
		};

		inline bool operator!=(const vec3& v) const {
			return !(*this == v);
		};

		inline vec3& operator=(const vec3& v) {
			this->x = v.x;
			this->y = v.y;
			this->z = v.z;
			return *this;
		}

		inline vec3 operator+(const vec3& v) const {
			return vec3(this->x + v.x, this->y + v.y, this->z + v.z);
		};

		inline vec3& operator+=(const vec3& v) {
			this->x += v.x;
			this->y += v.y;
			this->z += v.z;
			return *this;
		};

		inline vec3 operator-(const vec3& v) const {
			return vec3(this->x - v.x, this->y - v.y, this->z - v.z);
		};

		inline vec3& operator-=(const vec3& v) {
			this->x -= v.x;
			this->y -= v.y;
			this->z -= v.z;
			return *this;
		};

		inline vec3 operator*(const vec3& v) const {
			return vec3(this->x * v.x, this->y * v.y, this->z * v.z);
		};

		inline vec3 operator/(const vec3& v) const {
			return vec3(this->x / v.x, this->y / v.y, this->z / v.z);
		};

		inline vec3 operator-() const {
			return vec3(-this->x, -this->y, -this->z);
		};

		inline vec3 operator+(float scalar) const {
			return vec3(this->x + scalar, this->y + scalar, this->z + scalar);
		};

		inline vec3 operator-(float scalar) const {
			return vec3(this->x - scalar, this->y - scalar, this->z - scalar);
		};

		inline vec3 operator*(float scalar) const {
			return vec3(this->x * scalar, this->y * scalar, this->z * scalar);
		};

		inline vec3 operator/(float scalar) const {
			return vec3(this->x / scalar, this->y / scalar, this->z / scalar);
		};

		inline vec3 operator*(const mat3&) const;
	};
}
