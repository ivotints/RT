#pragma once

#define mat3x3 mat3

namespace glsl {
	class vec3;
	class mat3
	{
	private:
	public:
		union {
			float data[9];
			vec3 data_v[3];
		};

		CUDA_HOST CUDA_DEVICE inline mat3() {	// all elements set to zero
			std::memset(this->data, 0, sizeof(this->data));
		};
		CUDA_HOST CUDA_DEVICE inline mat3(float val) {	//initialize the diagonal of a matrix with all other elements set to zero
			std::memset(this->data, 0, sizeof(this->data));
			this->data[0] = val;
			this->data[4] = val;
			this->data[8] = val;
		};
		CUDA_HOST CUDA_DEVICE inline mat3(vec3 v0, vec3 v1, vec3 v2) {	// one column per argument
			this->data_v[0] = v0;	// first column
			this->data_v[1] = v1;	// second column
			this->data_v[2] = v2;	// third column
		};
		CUDA_HOST CUDA_DEVICE inline mat3(float e0, float e1, float e2,	// first column
			float e3, float e4, float e5,	// second column
			float e6, float e7, float e8)	// third column
		{
			this->data[0] = e0;
			this->data[1] = e1;
			this->data[2] = e2;
			this->data[3] = e3;
			this->data[4] = e4;
			this->data[5] = e5;
			this->data[6] = e6;
			this->data[7] = e7;
			this->data[8] = e8;
		};
		// CUDA_HOST CUDA_DEVICE inline mat3(mat4 m) {	// takes the upper-left 3x3 of the mat4
		// 	std::memset(this->data, 0, sizeof(this->data));
		// 	this->data[0] = m.data[ 0];
		// 	this->data[1] = m.data[ 1];
		// 	this->data[2] = m.data[ 2];
		// 	this->data[3] = m.data[ 4];
		// 	this->data[4] = m.data[ 5];
		// 	this->data[5] = m.data[ 6];
		// 	this->data[6] = m.data[ 8];
		// 	this->data[7] = m.data[ 9];
		// 	this->data[8] = m.data[10];
		// };
		CUDA_HOST CUDA_DEVICE inline ~mat3();

		inline vec3& operator[](int);
		inline bool operator==(const mat3&) const;
		inline bool operator!=(const mat3&) const;
		inline mat3& operator=(const mat3&);
		inline mat3 operator+(const mat3&) const;
		inline mat3 operator-(const mat3&) const;
		inline mat3 operator*(const mat3&) const;
		inline mat3 operator/(const mat3&) const;
		inline mat3 operator+(const float) const;
		inline mat3 operator-(const float) const;
		inline mat3 operator*(const float) const;
		inline mat3 operator/(const float) const;
		inline vec3 operator*(const vec3&) const;
	};
};
