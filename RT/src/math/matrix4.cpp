#include <cstring>
#include "matrix4.hpp"

void Matrix4::identity() {
	std::memset(m4, 0, sizeof(m4));
	m4[0] = m4[5] = m4[10] = m4[15] = 1.f;
}

#ifdef SSE4_1 // SSE4.1 version
	Matrix4 Matrix4::mul_sse4_1(const Matrix4& other) const {
		Matrix4 result;

		// Load rows of "other" once (row-major, so contiguous in memory)
		const __m128 b0 = _mm_load_ps(&other.m4[0]);   // row 0
		const __m128 b1 = _mm_load_ps(&other.m4[4]);   // row 1
		const __m128 b2 = _mm_load_ps(&other.m4[8]);   // row 2
		const __m128 b3 = _mm_load_ps(&other.m4[12]);  // row 3

		// For each row of "this"
		for (int r = 0; r < 4; ++r) {
			// Load row r of this matrix
			__m128 arow = _mm_load_ps(&m4[r * 4]);

			// Broadcast each element of the row
			__m128 a0 = _mm_shuffle_ps(arow, arow, _MM_SHUFFLE(0,0,0,0));
			__m128 a1 = _mm_shuffle_ps(arow, arow, _MM_SHUFFLE(1,1,1,1));
			__m128 a2 = _mm_shuffle_ps(arow, arow, _MM_SHUFFLE(2,2,2,2));
			__m128 a3 = _mm_shuffle_ps(arow, arow, _MM_SHUFFLE(3,3,3,3));

			// Multiply-accumulate: res = a0*b0 + a1*b1 + a2*b2 + a3*b3
			__m128 res = _mm_mul_ps(a0, b0);
			res = _mm_add_ps(res, _mm_mul_ps(a1, b1));
			res = _mm_add_ps(res, _mm_mul_ps(a2, b2));
			res = _mm_add_ps(res, _mm_mul_ps(a3, b3));

			// Store result row
			_mm_store_ps(&result.m4[r * 4], res);
		}
		return result;
	}

	Vector4 Matrix4::mul_sse4_1(const Vector4& v) const {
		__m128 vec = _mm_set_ps(v.w, v.z, v.y, v.x);

		__m128 row0 = _mm_set_ps(this->m4[12], this->m4[ 8], this->m4[4], this->m4[0]);
		__m128 row1 = _mm_set_ps(this->m4[13], this->m4[ 9], this->m4[5], this->m4[1]);
		__m128 row2 = _mm_set_ps(this->m4[14], this->m4[10], this->m4[6], this->m4[2]);
		__m128 row3 = _mm_set_ps(this->m4[15], this->m4[11], this->m4[7], this->m4[3]);

		__m128 r0 = _mm_dp_ps(vec, row0, 0xF1); // x
		__m128 r1 = _mm_dp_ps(vec, row1, 0xF2); // y
		__m128 r2 = _mm_dp_ps(vec, row2, 0xF4); // z
		__m128 r3 = _mm_dp_ps(vec, row3, 0xF8); // w

		__m128 result = _mm_or_ps(_mm_or_ps(r0, r1), _mm_or_ps(r2, r3));

		alignas(16) float out[4];
		_mm_store_ps(out, result);
		return Vector4(out[0], out[1], out[2], out[3]);
	}

#endif

// clear C++ version
Matrix4 Matrix4::mul_cpp(const Matrix4& other) const {
	Matrix4 result;
	for (int row = 0; row < 4; ++row) {
		for (int col = 0; col < 4; ++col) {
			for (int k = 0; k < 4; ++k) {
				result.m4[col + row * 4] += m4[k + row * 4] * other.m4[col + k * 4];
			}
		}
	}
	return result;
}

Vector4 Matrix4::mul_cpp(const Vector4& v) const {
	Vector4 result;
	result.x = this->m4[0] * v.x + this->m4[4] * v.y + this->m4[ 8] * v.z + this->m4[12] * v.w;
	result.y = this->m4[1] * v.x + this->m4[5] * v.y + this->m4[ 9] * v.z + this->m4[13] * v.w;
	result.z = this->m4[2] * v.x + this->m4[6] * v.y + this->m4[10] * v.z + this->m4[14] * v.w;
	result.w = this->m4[3] * v.x + this->m4[7] * v.y + this->m4[11] * v.z + this->m4[15] * v.w;
	return result;
}

Matrix4 Matrix4::operator*(const Matrix4& other) const {
	#ifdef SSE4_1
	   	return mul_sse4_1(other);
	#else
	   	return mul_cpp(other);
	#endif
}

Vector4 Matrix4::operator*(const Vector4& v4) const {
	#ifdef SSE4_1
		return mul_sse4_1(v4);
	#else
		return mul_cpp(v4);
	#endif
}

float& Matrix4::operator()(int row, int col){
	return m4[row + col * 4];
}

std::ostream& operator<<(std::ostream& os, const Matrix4& m) {
	return os << std::endl	<< "│ " << m.m4[0 ] << "\t" << m.m4[1 ] << "\t" << m.m4[2 ] << "\t" << m.m4[3 ] << " │" << std::endl
							<< "│ " << m.m4[4 ] << "\t" << m.m4[5 ] << "\t" << m.m4[6 ] << "\t" << m.m4[7 ] << " │" << std::endl
							<< "│ " << m.m4[8 ] << "\t" << m.m4[9 ] << "\t" << m.m4[10] << "\t" << m.m4[11] << " │" << std::endl
							<< "│ " << m.m4[12] << "\t" << m.m4[13] << "\t" << m.m4[14] << "\t" << m.m4[15] << " │" << std::endl;
}
