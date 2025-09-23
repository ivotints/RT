#pragma once

/*
{ x, y, z, w } Useful when accessing vectors that represent points or normals
{ r, g, b, a } Useful when accessing vectors that represent colors
{ s, t, p, q } Useful when accessing vectors that represent texture coordinates
*/

namespace glsl {
	class mat4;
	class alignas(16) vec4
	{
	private:
	public:
		float x, y, z, w;
		float& r, & g, & b, & a;
		float& s, & t, & p, & q;

		CUDA_HOST CUDA_DEVICE inline vec4() :
			x(0.f), y(0.f), z(0.f), w(0.f),
			r(x), g(y), b(z), a(w),
        	s(x), t(y), p(z), q(w)
		{};		
		CUDA_HOST CUDA_DEVICE inline vec4(float _x, float _y, float _z, float _w) :
			x(_x), y(_y), z(_z), w(_w),
			r(x), g(y), b(z), a(w),
        	s(x), t(y), p(z), q(w)
		{};
		// CUDA_HOST CUDA_DEVICE inline vec4(vec3 v, float _w) :
		// 	x(v.x), y(v.y), z(v.z), w(_w),
		// 	r(x), g(y), b(z), a(w),
        // 	s(x), t(y), p(z), q(w)
		// {};
		// CUDA_HOST CUDA_DEVICE inline vec4(float _x, vec3 v) :
		// 	x(_x), y(v.x), z(v.y), w(v.z),
		// 	r(x), g(y), b(z), a(w),
        // 	s(x), t(y), p(z), q(w)
		// {};
		// CUDA_HOST CUDA_DEVICE inline vec4(vec2 v0, vec2 v1) :
		// 	x(v0.x), y(v0.y), z(v1.x), w(v1.y),
		// 	r(x), g(y), b(z), a(w),
        // 	s(x), t(y), p(z), q(w)
		// {};
		CUDA_HOST CUDA_DEVICE inline vec4(float val) :
			x(val), y(val), z(val), w(val),
			r(x), g(y), b(z), a(w),
			s(x), t(y), p(z), q(w)
		{}
		CUDA_HOST CUDA_DEVICE inline ~vec4() {};

		// CUDA_HOST CUDA_DEVICE inline vec4& operator=(const vec4& other) {
		// 	if (this == &other)
		// 		return *this;
		// 	this->x = other.x;
		// 	this->y = other.y;
		// 	this->z = other.z;
		// 	this->w = other.w;
		// 	this->r = this->x;
		// 	this->g = this->y;
		// 	this->b = this->z;
		// 	this->a = this->w;
		// 	this->s = this->x;
		// 	this->t = this->y;
		// 	this->p = this->z;
		// 	this->q = this->w;
		// };
		
		inline float& operator[](int);
		inline bool operator==(const vec4&) const;
		inline bool operator!=(const vec4&) const;
		inline vec4& operator=(const vec4&);
		inline vec4 operator+(const vec4&) const;
		inline vec4 operator-(const vec4&) const;
		inline vec4 operator*(const vec4&) const;
		inline vec4 operator/(const vec4&) const;
		inline vec4 operator+(const float) const;
		inline vec4 operator-(const float) const;
		inline vec4 operator*(const float) const;
		inline vec4 operator/(const float) const;
		inline vec4 operator-() const;
		inline vec4 operator*(const mat4) const;

		#ifdef __CUDACC__	// CUDA version
			CUDA_DEVICE vec4 mul_cu(const mat4&) const;
		#endif
	};
};
