#pragma once

/*
{ x, y, z, w } Useful when accessing vectors that represent points or normals
{ r, g, b, a } Useful when accessing vectors that represent colors
{ s, t, p, q } Useful when accessing vectors that represent texture coordinates
*/

class alignas(16) vec4
{
private:
public:
	union
	{
		float x, y, z, w;
		float data[4];
	};
	
	float& r = x, & g = y, & b = z, & a = w;
	float& s = x, & t = y, & p = z, & q = w;

	CUDA_HOST CUDA_DEVICE inline vec4()
	{
		this->x = 0.f;
		this->y = 0.f;
		this->z = 0.f;
		this->w = 0.f;
		this->r = this->x;
		this->g = this->y;
		this->b = this->z;
		this->a = this->w;
		this->s = this->x;
		this->t = this->y;
		this->p = this->z;
		this->q = this->w;
	};
	CUDA_HOST CUDA_DEVICE inline vec4(float _x, float _y, float _z, float _w)
	{
		this->x = _x;
		this->y = _y;
		this->z = _z;
		this->w = _w;
		this->r = this->x;
		this->g = this->y;
		this->b = this->z;
		this->a = this->w;
		this->s = this->x;
		this->t = this->y;
		this->p = this->z;
		this->q = this->w;
	};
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
	CUDA_HOST CUDA_DEVICE inline vec4(float val)
	{
		this->x = val;
		this->y = val;
		this->z = val;
		this->w = val;
		this->r = this->x;
		this->g = this->y;
		this->b = this->z;
		this->a = this->w;
		this->s = this->x;
		this->t = this->y;
		this->p = this->z;
		this->q = this->w;
	}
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
	
	inline float& operator[](int idx) {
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
		case 3:
				return this->w;
			break;
		default:
				return this->w;
			break;
		}
	}

	inline bool operator==(const vec4& other) const {
		return std::fabs(this->x - other.x) < FLT_EPSILON &&
			std::fabs(this->y - other.y) < FLT_EPSILON  &&
			std::fabs(this->z - other.z) < FLT_EPSILON  &&
			std::fabs(this->w - other.w) < FLT_EPSILON;
	}
	
	inline bool operator!=(const vec4& other) const {
		return !(*this == other);
	}
	
	inline vec4& operator=(const vec4& other) {
			if (this == &other)
				return *this;
			this->x = other.x;
			this->y = other.y;
			this->z = other.z;
			this->w = other.w;
			this->r = this->x;
			this->g = this->y;
			this->b = this->z;
			this->a = this->w;
			this->s = this->x;
			this->t = this->y;
			this->p = this->z;
			this->q = this->w;
	}
	
	inline vec4 operator+(const vec4& other) const {
		#ifdef SSE4_1
			__m128 _a = _mm_load_ps(this->data);
			__m128 _b = _mm_load_ps(other.data);
			__m128 _r = _mm_add_ps(_a, _b);
			alignas(16) float out[4];
			_mm_store_ps(out, _r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x + other.x, this->y + other.y, this->z + other.z, this->w + other.w);
		#endif
	}
	
	inline vec4 operator-(const vec4& other) const {
		#ifdef SSE4_1
			__m128 _a = _mm_load_ps(this->data);
			__m128 _b = _mm_load_ps(other.data);
			__m128 _r = _mm_sub_ps(_a, _b);
			alignas(16) float out[4];
			_mm_store_ps(out, _r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x - other.x, this->y - other.y, this->z - other.z, this->w - other.w);
		#endif
	}

	inline vec4 operator*(const vec4& other) const {
		#ifdef SSE4_1
			__m128 _a = _mm_load_ps(this->data);
			__m128 _b = _mm_load_ps(other.data);
			__m128 _r = _mm_mul_ps(_a, _b);
			alignas(16) float out[4];
			_mm_store_ps(out, _r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x * other.x, this->y * other.y, this->z * other.z, this->w * other.w);
		#endif
	}

	inline vec4 operator/(const vec4& other) const {
		#ifdef SSE4_1
			__m128 _a = _mm_load_ps(this->data);
			__m128 _b = _mm_load_ps(other.data);
			__m128 _r = _mm_div_ps(_a, _b);
			alignas(16) float out[4];
			_mm_store_ps(out, _r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x / other.x, this->y / other.y, this->z / other.z, this->w / other.w);
		#endif
	}

	inline vec4 operator+(const float scalar) const {
		#ifdef SSE4_1
			__m128 _a = _mm_load_ps(this->data);
			__m128 _s = _mm_set1_ps(scalar);
			__m128 _r = _mm_add_ps(_a, _s);
			alignas(16) float out[4];
			_mm_store_ps(out, _r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x + scalar, this->y + scalar, this->z + scalar, this->w + scalar);
		#endif
	}

	inline vec4 operator-(const float scalar) const {
		#ifdef SSE4_1
			__m128 _a = _mm_load_ps(this->data);
			__m128 _s = _mm_set1_ps(scalar);
			__m128 _r = _mm_sub_ps(_a, _s);
			alignas(16) float out[4];
			_mm_store_ps(out, _r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x - scalar, this->y - scalar, this->z - scalar, this->w - scalar);
		#endif
	}

	inline vec4 operator*(const float scalar) const {
		#ifdef SSE4_1
			__m128 _a = _mm_load_ps(this->data);
			__m128 _s = _mm_set1_ps(scalar);
			__m128 _r = _mm_mul_ps(_a, _s);
			alignas(16) float out[4];
			_mm_store_ps(out, _r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x * scalar, this->y * scalar, this->z * scalar, this->w * scalar);
		#endif
	}
	
	inline vec4 operator/(const float scalar) const {
		#ifdef SSE4_1
			__m128 _a = _mm_load_ps(this->data);
			__m128 _s = _mm_set1_ps(scalar);
			__m128 _r = _mm_div_ps(_a, _s);
			alignas(16) float out[4];
			_mm_store_ps(out, _r);
			return vec4(out[0], out[1], out[2], out[3]);
		#else
			return vec4(this->x / scalar, this->y / scalar, this->z / scalar, this->w / scalar);
		#endif
	}

	inline vec4 operator-() const {
		return vec4(-this->x, -this->y, -this->z, -this->w);
	}

	#ifdef __CUDACC__	// CUDA version
		CUDA_DEVICE vec4 mul_cu(const mat4&) const;
	#endif
};
