#pragma once
#include "glsl.hpp"

#define mat2x2 mat2

namespace glsl {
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
			this->data[ 0] = e0;
			this->data[ 1] = e1;
			this->data[ 2] = e2;
			this->data[ 3] = e3;
		};

		CUDA_HOST CUDA_DEVICE inline ~mat2() {};

		/*
		Multiply matrix x by matrix y component-wise, i.e.,
		result[i][j] is the scalar product of x[i][j] and y[i][j].
		*/
		mat2 matrixCompMult(mat2 x, mat2 y);
		
		/*
		Treats the first parameter c as a column vector
		(matrix with one column) and the second
		parameter r as a row vector (matrix with one
		row) and does a linear algebraic matrix multiply
		c * r, yielding a matrix whose number of rows is
		the number of components in c and whose
		number of columns is the number of
		components in r.
		*/
		mat2 outerProduct(vec2 c, vec2 r);

		/*Returns a matrix that is the transpose of m. The
		input matrix m is not modified.*/
		mat2 transpose(mat2 m);

		/*
		Returns the determinant of m.
		*/
		float determinant(mat2 m);

		/*
		Returns a matrix that is the inverse of m. The
		input matrix m is not modified. The values in the
		returned matrix are undefined if m is singular
		or poorly-conditioned (nearly singular).
		*/
		mat2 inverse(mat2 m);

		vec2& operator[](int);
		mat2 operator*(mat2);
	};
};
