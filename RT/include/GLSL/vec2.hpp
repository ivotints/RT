#pragma once

namespace glsl {
	class mat2;
	class vec2
	{
	private:
	public:
		float x, y;

		CUDA_HOST CUDA_DEVICE inline vec2() :
			x(0.f), y(0.f)
		{};
		CUDA_HOST CUDA_DEVICE inline vec2(float _x, float _y) :	// initializes a vec2 with 2 floats
			x(_x), y(_y)
		{};
		// CUDA_HOST CUDA_DEVICE inline vec2(vec3 v) :	// drops the third component of a vec3
		// 	x(v.x), y(v.y)
		// {};
		CUDA_HOST CUDA_DEVICE inline ~vec2() {};

		inline float& operator[](int);
		inline bool operator==(const vec2&) const;
		inline bool operator!=(const vec2&) const;
		inline vec2& operator=(const vec2&);
		inline vec2 operator+(const vec2&) const;
		inline vec2 operator-(const vec2&) const;
		inline vec2 operator*(const vec2&) const;
		inline vec2 operator/(const vec2&) const;
		inline vec2 operator+(const float) const;
		inline vec2 operator-(const float) const;
		inline vec2 operator*(const float) const;
		inline vec2 operator/(const float) const;
		inline vec2 operator-() const;
		inline vec2 operator*(const mat2) const;
	};
};
