#pragma once

#define mat2x2 mat2

namespace glsl {
	class vec2;
	class mat2
	{
	private:
	public:
		union {
			float data[9];
			vec2 data_v[3];
		};

		CUDA_HOST CUDA_DEVICE inline mat2() {	// all elements set to zero
			std::memset(this->data, 0, sizeof(this->data));
		};
		CUDA_HOST CUDA_DEVICE inline mat2(float val) {	//initialize the diagonal of a matrix with all other elements set to zero
			std::memset(this->data, 0, sizeof(this->data));
			this->data[0] = val;
			this->data[3] = val;
		};
		CUDA_HOST CUDA_DEVICE inline mat2(vec2 v0, vec2 v1) {	// one column per argument
			this->data_v[0] = v0;	// first column
			this->data_v[1] = v1;	// second column
		};
		CUDA_HOST CUDA_DEVICE inline mat2(float e0, float e1,	// first column
			float e2, float e3)	// second column
		{
			this->data[0] = e0;
			this->data[1] = e1;
			this->data[2] = e2;
			this->data[3] = e3;
		};

		CUDA_HOST CUDA_DEVICE inline ~mat2() {};

		inline vec2& operator[](int);
		inline bool operator==(const mat2&) const;
		inline bool operator!=(const mat2&) const;
		inline mat2& operator=(const mat2&);
		inline mat2 operator+(const mat2&) const;
		inline mat2 operator-(const mat2&) const;
		inline mat2 operator*(const mat2&) const;
		inline mat2 operator/(const mat2&) const;
		inline mat2 operator+(const float) const;
		inline mat2 operator-(const float) const;
		inline mat2 operator*(const float) const;
		inline mat2 operator/(const float) const;
		inline vec2 operator*(const vec2&) const;
	};
};
