#pragma once

#include "GLSL/types.hpp"
#include "GLSL/vec4.hpp"

namespace glsl {
	template<>
	struct mat<4, 4> {
		union {
			vec4 column[4];
			float data[16];
		};

		CUDA_DEVICE static int length(){return 4;};

		CUDA_DEVICE mat() :
			column{vec4(), vec4(), vec4(), vec4()}
		{};

		CUDA_DEVICE mat(vec4 v0, vec4 v1, vec4 v2, vec4 v3) :
			column{v0, v1, v2, v3}
		{};

		CUDA_DEVICE mat(const mat4& m) :
			column{vec4(m[0]), vec4(m[1]), vec4(m[2]), vec4(m[3])}
		{};

		CUDA_DEVICE mat(float scalar) :
			column{vec4(scalar, 0.f, 0.f, 0.f), vec4(0.f, scalar, 0.f, 0.f), vec4(0.f, 0.f, scalar, 0.f), vec4(0.f, 0.f, 0.f, scalar)}
		{};

		CUDA_DEVICE mat(float x0, float y0, float z0, float w0, float x1, float y1, float z1, float w1, float x2, float y2, float z2, float w2, float x3, float y3, float z3, float w3) :
			column{vec4(x0, y0, z0, w0), vec4(x1, y1, z1, w1), vec4(x2, y2, z2, w2), vec4(x3, y3, z3, w3)}
		{};

		CUDA_DEVICE  vec4& operator[](int i) {
			switch(i) {
				case 0:
				case 1:
				case 2:
				case 3:
					return this->column[i];
				default:
					return this->column[0];
				};
		};

		CUDA_DEVICE  const vec4& operator[](int i) const {
			switch(i) {
				case 0:
				case 1:
				case 2:
					return this->column[i];
				default:
					return this->column[0];
				};
		};

		CUDA_DEVICE bool operator==(const mat4& m) const {
			return (*this)[0] == m[0] &&
				(*this)[1] == m[1] &&
				(*this)[2] == m[2] &&
				(*this)[2] == m[3];
		};

		CUDA_DEVICE bool operator!=(const mat4& m) const {
			return !(*this == m);
		};

		CUDA_DEVICE mat4& operator=(const mat4& m) {
			(*this)[0] = m[0];
			(*this)[1] = m[1];
			(*this)[2] = m[2];
			(*this)[3] = m[3];
			return *this;
		};

		CUDA_DEVICE mat4 operator+(const mat4& m) const {
			return mat4((*this)[0] + m[0],
				(*this)[1] + m[1],
				(*this)[2] + m[2],
				(*this)[3] + m[3]);
		};

		CUDA_DEVICE mat4 operator-(const mat4& m) const {
			return mat4((*this)[0] - m[0],
				(*this)[1] - m[1],
				(*this)[2] - m[2],
				(*this)[3] - m[3]);
		};

		CUDA_DEVICE mat4 operator*(const mat4& m) const {
			#ifdef SSE4_1
				alignas(16) float col[4][4];
				__m128 _c[4], _x[4], _y[4], _z[4], _w[4], _r;

				for (int i = 0; i < 4; ++i) {
					_c[i] = _mm_load_ps((*this)[i]);
					_x[i] = _mm_set1_ps(m[i][0]);
					_y[i] = _mm_set1_ps(m[i][1]);
					_z[i] = _mm_set1_ps(m[i][2]);
					_w[i] = _mm_set1_ps(m[i][3]);
				};

				for (int i = 0; i < 4; ++i) {
					_r = _mm_add_ps(
					_mm_add_ps(
						_mm_mul_ps(_c[0], _x[i]),
						_mm_mul_ps(_c[1], _y[i])
					),
					_mm_add_ps(
						_mm_mul_ps(_c[2], _z[i]),
						_mm_mul_ps(_c[3], _w[i])
					)
					);
					_mm_store_ps(col[i], _r);
				};
				return mat4(
					// column 0
					col[0][3], col[0][2], col[0][1], col[0][0],
					// column 1
					col[1][3], col[1][2], col[1][1], col[1][0],
					// column 2
					col[2][3], col[2][2], col[2][1], col[2][0],
					// column 3
					col[3][3], col[3][2], col[3][1], col[3][0],
				);
			#else
				return mat4(
					// column 0
					(*this)[0][0] * m[0][0] + (*this)[1][0] * m[0][1] + (*this)[2][0] * m[0][2] + (*this)[3][0] * m[0][3],
					(*this)[0][1] * m[0][0] + (*this)[1][1] * m[0][1] + (*this)[2][1] * m[0][2] + (*this)[3][1] * m[0][3],
					(*this)[0][2] * m[0][0] + (*this)[1][2] * m[0][1] + (*this)[2][2] * m[0][2] + (*this)[3][2] * m[0][3],
					(*this)[0][3] * m[0][0] + (*this)[1][3] * m[0][1] + (*this)[2][3] * m[0][2] + (*this)[3][3] * m[0][3],
					// column 1
					(*this)[0][0] * m[1][0] + (*this)[1][0] * m[1][1] + (*this)[2][0] * m[1][2] + (*this)[3][0] * m[1][3],
					(*this)[0][1] * m[1][0] + (*this)[1][1] * m[1][1] + (*this)[2][1] * m[1][2] + (*this)[3][1] * m[1][3],
					(*this)[0][2] * m[1][0] + (*this)[1][2] * m[1][1] + (*this)[2][2] * m[1][2] + (*this)[3][2] * m[1][3],
					(*this)[0][3] * m[1][0] + (*this)[1][3] * m[1][1] + (*this)[2][3] * m[1][2] + (*this)[3][3] * m[1][3],
					// column 2
					(*this)[0][0] * m[2][0] + (*this)[1][0] * m[2][1] + (*this)[2][0] * m[2][2] + (*this)[3][0] * m[2][3],
					(*this)[0][1] * m[2][0] + (*this)[1][1] * m[2][1] + (*this)[2][1] * m[2][2] + (*this)[3][1] * m[2][3],
					(*this)[0][2] * m[2][0] + (*this)[1][2] * m[2][1] + (*this)[2][2] * m[2][2] + (*this)[3][2] * m[2][3],
					(*this)[0][3] * m[2][0] + (*this)[1][3] * m[2][1] + (*this)[2][3] * m[2][2] + (*this)[3][3] * m[2][3],
					// column 3
					(*this)[0][0] * m[3][0] + (*this)[1][0] * m[3][1] + (*this)[2][0] * m[3][2] + (*this)[3][0] * m[3][3],
					(*this)[0][1] * m[3][0] + (*this)[1][1] * m[3][1] + (*this)[2][1] * m[3][2] + (*this)[3][1] * m[3][3],
					(*this)[0][2] * m[3][0] + (*this)[1][2] * m[3][1] + (*this)[2][2] * m[3][2] + (*this)[3][2] * m[3][3],
					(*this)[0][3] * m[3][0] + (*this)[1][3] * m[3][1] + (*this)[2][3] * m[3][2] + (*this)[3][3] * m[3][3]);
			#endif
		};

		CUDA_DEVICE mat4 operator/(const mat4& m) const {
			return mat4((*this)[0] / m[0],
				(*this)[1] / m[1],
				(*this)[2] / m[2],
				(*this)[3] / m[3]);
		};

		CUDA_DEVICE mat4 operator-() const {
			return mat4(-(*this)[0], -(*this)[1], -(*this)[2], -(*this)[3]);
		};

		CUDA_DEVICE mat4 operator+(const float scalar) const {
			return mat4((*this)[0] + scalar,
				(*this)[1] + scalar,
				(*this)[2] + scalar,
				(*this)[3] + scalar);
		};

		CUDA_DEVICE mat4 operator-(const float scalar) const {
			return mat4((*this)[0] - scalar,
				(*this)[1] - scalar,
				(*this)[2] - scalar,
				(*this)[3] - scalar);
		};

		CUDA_DEVICE mat4 operator*(const float scalar) const {
			return mat4((*this)[0] * scalar,
				(*this)[1] * scalar,
				(*this)[2] * scalar,
				(*this)[3] * scalar);
		};

		CUDA_DEVICE mat4 operator/(const float scalar) const {
			return mat4((*this)[0] / scalar,
				(*this)[1] / scalar,
				(*this)[2] / scalar,
				(*this)[3] / scalar);
		};

		CUDA_DEVICE vec4 operator*(const vec4& v) const {
			return vec4(
				(*this)[0][0] * v[0] + (*this)[1][0] * v[1] + (*this)[2][0] * v[2] + (*this)[3][0] * v[3],
				(*this)[0][1] * v[0] + (*this)[1][1] * v[1] + (*this)[2][1] * v[2] + (*this)[3][1] * v[3],
				(*this)[0][2] * v[0] + (*this)[1][2] * v[1] + (*this)[2][2] * v[2] + (*this)[3][2] * v[3],
				(*this)[0][3] * v[0] + (*this)[1][3] * v[1] + (*this)[2][3] * v[2] + (*this)[3][3] * v[3]
			);
		};
	};
}


// #pragma once

// #define mat4x4 mat4

// class alignas(16) mat4
// {
// private:
// public:
// 	union {
// 		float data[16];
// 		vec4 data_v[4];
// 	};
	
// 	CUDA_DEVICE inline mat4() {	// all elements set to zero
// 		std::memset(this->data, 0, sizeof(this->data));
// 	};
// 	CUDA_DEVICE inline mat4(float val) {	//initialize the diagonal of a matrix with all other elements set to zero
// 		std::memset(this->data, 0, sizeof(this->data));
// 		this->data[0] = val;
// 		this->data[5] = val;
// 		this->data[10] = val;
// 		this->data[15] = val;
// 	};
// 	CUDA_DEVICE inline mat4(vec4 v0, vec4 v1, vec4 v2, vec4 v3) {	// one column per argument
// 		this->data_v[0] = v0;	// first column
// 		this->data_v[1] = v1;	// second column
// 		this->data_v[2] = v2;	// third column
// 		this->data_v[3] = v3;	// fourth column
// 	};
// 	CUDA_DEVICE inline mat4(float e0, float e1, float e2, float e3,	// first column
// 		float e4, float e5, float e6, float e7,			// second column
// 		float e8, float e9, float e10, float e11,		// third column
// 		float e12, float e13, float e14, float e15)		// fourth column
// 	{
// 		this->data[ 0] = e0;
// 		this->data[ 1] = e1;
// 		this->data[ 2] = e2;
// 		this->data[ 3] = e3;
// 		this->data[ 4] = e4;
// 		this->data[ 5] = e5;
// 		this->data[ 6] = e6;
// 		this->data[ 7] = e7;
// 		this->data[ 8] = e8;
// 		this->data[ 9] = e9;
// 		this->data[10] = e10;
// 		this->data[11] = e11;
// 		this->data[12] = e12;
// 		this->data[13] = e13;
// 		this->data[14] = e14;
// 		this->data[15] = e15;
// 	};
// 	// CUDA_DEVICE inline mat4(mat3 m) {	// puts the mat3x3 in the upper-left, sets the lower right component to 1, and the rest to 0
// 	// 	std::memset(this->data, 0, sizeof(this->data));
// 	// 	this->data[ 0] = m.data[0];
// 	// 	this->data[ 1] = m.data[1];
// 	// 	this->data[ 2] = m.data[2];
// 	// 	this->data[ 4] = m.data[3];
// 	// 	this->data[ 5] = m.data[4];
// 	// 	this->data[ 6] = m.data[5];
// 	// 	this->data[ 8] = m.data[6];
// 	// 	this->data[ 9] = m.data[7];
// 	// 	this->data[10] = m.data[8];
// 	// 	this->data[15] = 1.f;
// 	// };
// 	inline ~mat4() {};

// 	inline vec4& operator[](int);
// 	inline bool operator==(const mat4&) const;
// 	inline bool operator!=(const mat4&) const;
// 	inline mat4& operator=(const mat4&);
// 	inline mat4 operator+(const mat4&) const;
// 	inline mat4 operator-(const mat4&) const;
// 	inline mat4 operator*(const mat4&) const;
// 	inline mat4 operator/(const mat4&) const;
// 	inline mat4 operator+(const float) const;
// 	inline mat4 operator-(const float) const;
// 	inline mat4 operator*(const float) const;
// 	inline mat4 operator/(const float) const;
// 	inline vec4 operator*(const vec4&) const;
// };
