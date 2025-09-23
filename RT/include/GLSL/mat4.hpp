#pragma once

#define mat4x4 mat4

namespace glsl {
	class vec4;
	class alignas(16) mat4
	{
	private:
	public:
		union {
			float data[16];
			vec4 data_v[4];
		};
		
		CUDA_HOST CUDA_DEVICE inline mat4() {	// all elements set to zero
			std::memset(this->data, 0, sizeof(this->data));
		};
		CUDA_HOST CUDA_DEVICE inline mat4(float val) {	//initialize the diagonal of a matrix with all other elements set to zero
			std::memset(this->data, 0, sizeof(this->data));
			this->data[0] = val;
			this->data[5] = val;
			this->data[10] = val;
			this->data[15] = val;
		};
		CUDA_HOST CUDA_DEVICE inline mat4(vec4 v0, vec4 v1, vec4 v2, vec4 v3) {	// one column per argument
			this->data_v[0] = v0;	// first column
			this->data_v[1] = v1;	// second column
			this->data_v[2] = v2;	// third column
			this->data_v[3] = v3;	// fourth column
		};
		CUDA_HOST CUDA_DEVICE inline mat4(float e0, float e1, float e2, float e3,	// first column
			float e4, float e5, float e6, float e7,			// second column
			float e8, float e9, float e10, float e11,		// third column
			float e12, float e13, float e14, float e15)		// fourth column
		{
			this->data[ 0] = e0;
			this->data[ 1] = e1;
			this->data[ 2] = e2;
			this->data[ 3] = e3;
			this->data[ 4] = e4;
			this->data[ 5] = e5;
			this->data[ 6] = e6;
			this->data[ 7] = e7;
			this->data[ 8] = e8;
			this->data[ 9] = e9;
			this->data[10] = e10;
			this->data[11] = e11;
			this->data[12] = e12;
			this->data[13] = e13;
			this->data[14] = e14;
			this->data[15] = e15;
		};
		// CUDA_HOST CUDA_DEVICE inline mat4(mat3 m) {	// puts the mat3x3 in the upper-left, sets the lower right component to 1, and the rest to 0
		// 	std::memset(this->data, 0, sizeof(this->data));
		// 	this->data[ 0] = m.data[0];
		// 	this->data[ 1] = m.data[1];
		// 	this->data[ 2] = m.data[2];
		// 	this->data[ 4] = m.data[3];
		// 	this->data[ 5] = m.data[4];
		// 	this->data[ 6] = m.data[5];
		// 	this->data[ 8] = m.data[6];
		// 	this->data[ 9] = m.data[7];
		// 	this->data[10] = m.data[8];
		// 	this->data[15] = 1.f;
		// };
		CUDA_HOST CUDA_DEVICE inline ~mat4() {};

		inline vec4& operator[](int);
		inline bool operator==(const mat4&) const;
		inline bool operator!=(const mat4&) const;
		inline mat4& operator=(const mat4&);
		inline mat4 operator+(const mat4&) const;
		inline mat4 operator-(const mat4&) const;
		inline mat4 operator*(const mat4&) const;
		inline mat4 operator/(const mat4&) const;
		inline mat4 operator+(const float) const;
		inline mat4 operator-(const float) const;
		inline mat4 operator*(const float) const;
		inline mat4 operator/(const float) const;
		inline vec4 operator*(const vec4&) const;
	};
};
