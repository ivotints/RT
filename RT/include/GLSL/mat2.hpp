#pragma once

#include "GLSL/types.hpp"

namespace glsl {
	template<typename T>
	struct mat<4, 4, T> {
		union {
			struct { T x, y, z, w; };
			struct { T r, g, b, a; };
			struct { T s, t, p, q; };
			T data[4];
		};
	};
}

// class mat2
// {
// private:
// public:
// 	union {
// 		float data[9];
// 		vec2 data_v[3];
// 	};

// 	CUDA_HOST CUDA_DEVICE inline mat2() {	// all elements set to zero
// 		std::memset(this->data, 0, sizeof(this->data));
// 	};
// 	CUDA_HOST CUDA_DEVICE inline mat2(float val) {	//initialize the diagonal of a matrix with all other elements set to zero
// 		std::memset(this->data, 0, sizeof(this->data));
// 		this->data[0] = val;
// 		this->data[3] = val;
// 	};
// 	CUDA_HOST CUDA_DEVICE inline mat2(vec2 v0, vec2 v1) {	// one column per argument
// 		this->data_v[0] = v0;	// first column
// 		this->data_v[1] = v1;	// second column
// 	};
// 	CUDA_HOST CUDA_DEVICE inline mat2(float e0, float e1,	// first column
// 		float e2, float e3)	// second column
// 	{
// 		this->data[0] = e0;
// 		this->data[1] = e1;
// 		this->data[2] = e2;
// 		this->data[3] = e3;
// 	};

// 	CUDA_HOST CUDA_DEVICE inline ~mat2() {};

// 	inline vec2& operator[](int idx) {
// 		return this->data_v[idx];
// 	}

// 	inline bool operator==(const mat2& other) const {
// 		return this->data_v[0] == other.data_v[0] &&
// 			this->data_v[1] == other.data_v[1];
// 	}

// 	inline bool operator!=(const mat2& other) const {
// 		return !(*this == other);
// 	}

// 	inline mat2& operator=(const mat2& other) {
// 		if (this == &other)
// 			return *this;
// 		this->data_v[0] = other.data_v[0];
// 		this->data_v[1] = other.data_v[1];
// 	}

// 	inline mat2 operator+(const mat2& other) const {
// 		return mat2(this->data_v[0] + other.data_v[0], this->data_v[1] + other.data_v[1]);
// 	}

// 	inline mat2 operator-(const mat2& other) const {
// 		return mat2(this->data_v[0] - other.data_v[0], this->data_v[1] - other.data_v[1]);
// 	}

// 	inline mat2 operator*(const mat2& other) const {
// 		return mat2(this->data_v[0].x *  other.data_v[0].x + this->data_v[1].x *  other.data_v[0].y,
// 			this->data_v[0].x *  other.data_v[1].x + this->data_v[1].x *  other.data_v[1].y,
// 			this->data_v[0].y *  other.data_v[0].y + this->data_v[1].y *  other.data_v[0].y,
// 			this->data_v[0].y *  other.data_v[1].y + this->data_v[1].y *  other.data_v[1].y);
// 	}

// 	inline mat2 operator/(const mat2& other) const {
// 		return mat2(this->data_v[0] / other.data_v[0], this->data_v[1] / other.data_v[1]);
// 	}

// 	inline mat2 operator+(const float scalar) const {
// 		return mat2(this->data_v[0] + scalar, this->data_v[1] + scalar);
// 	}

// 	inline mat2 operator-(const float scalar) const {
// 		return mat2(this->data_v[0] - scalar, this->data_v[1] - scalar);
// 	}

// 	inline mat2 operator*(const float scalar) const {
// 		return mat2(this->data_v[0] * scalar, this->data_v[1] * scalar);
// 	}

// 	inline mat2 operator/(const float scalar) const {
// 		return mat2(this->data_v[0] / scalar, this->data_v[1] / scalar);
// 	}

// 	inline vec2 operator*(const vec2& v) const {
// 		return vec2(this->data_v[0].x * v.x + this->data_v[1].x * v.y,
// 			this->data_v[0].y * v.x + this->data_v[1].y * v.y);
// 	}
// };
