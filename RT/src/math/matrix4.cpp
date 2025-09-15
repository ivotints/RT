#include <cstring>
#include "matrix4.hpp"

void Matrix4::identity() {
	std::memset(m4, 0, sizeof(m4));
	m4[0] = m4[5] = m4[10] = m4[15] = 1.f;
}

#ifdef SSE4_1 // SSE4.1 version
	Matrix4 Matrix4::m4_mul_sse4_1(const Matrix4& other) const {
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
	
	// Vector4 Matrix4::v4_mul_sse4_1(const Vector4& v) const {

	// }
	
	// Vector3 Matrix4::v3_mul_sse4_1(const Vector3& v, const float w) const {

	// }
#endif

// clear C++ version
Matrix4 Matrix4::m4_mul_cpp(const Matrix4& other) const {
	Matrix4 result;
	// // just for fun :)
	// for (int i = 0; i < 4; ++i) {
	// 	int n = 0;
	// 	result.m4[i		] = m4[n  ] * other.m4[0 ] + m4[++n] * other.m4[1 ] + m4[++n] * other.m4[2 ] + m4[++n] * other.m4[3];
	// 	result.m4[i + 4	] = m4[++n] * other.m4[4 ] + m4[++n] * other.m4[5 ] + m4[++n] * other.m4[6 ] + m4[++n] * other.m4[7];
	// 	result.m4[i + 8	] = m4[++n] * other.m4[8 ] + m4[++n] * other.m4[9 ] + m4[++n] * other.m4[10] + m4[++n] * other.m4[11];
	// 	result.m4[i + 12] = m4[++n] * other.m4[12] + m4[++n] * other.m4[13] + m4[++n] * other.m4[14] + m4[++n] * other.m4[15];
	// }
	for (int row = 0; row < 4; ++row) {
		for (int col = 0; col < 4; ++col) {
			for (int k = 0; k < 4; ++k) {
				result.m4[col + row * 4] += m4[k + row * 4] * other.m4[col + k * 4];
			}
		}
	}
	return result;
}
	
Vector4 Matrix4::v4_mul_cpp(const Vector4& v) const {
	Vector4 result;

	result.x = m4[0] * v.x + m4[1] * v.y + m4[2]  * v.z + m4[3]  * v.w;
	result.y = m4[4] * v.x + m4[5] * v.y + m4[6]  * v.z + m4[7]  * v.w;
	result.z = m4[8] * v.x + m4[9] * v.y + m4[10] * v.z + m4[11] * v.w;
	result.w = m4[12]* v.x + m4[13]* v.y + m4[14] * v.z + m4[15] * v.w;

	return result;
}
	
// Vector3 Matrix4::v3_mul_cpp(const Vector3& v, const float w) const {

// }

Matrix4 Matrix4::operator*(const Matrix4& other) const {
	#ifdef SSE4_1
	   	return m4_mul_sse4_1(other);
	#else
	   	return m4_mul_cpp(other);
	#endif
}

// Vector4 Matrix4::operator*(const Vector4& v4) const {
// 	#ifdef SSE4_1
// 	   	return v4_mul_sse4_1(v4);
// 	#else
// 	   	return v4_mul_cpp(v4);
// 	#endif
// }

// Vector3 Matrix4::operator*(const Vector3& v3) const {
// 	#ifdef SSE4_1
// 	   	return v3_mul_sse4_1(v3);
// 	#else
// 	   	return v3_mul_cpp(v3);
// 	#endif
// }

float& Matrix4::operator()(int row, int col){
	return m4[row * 4 + col];
}

std::ostream& operator<<(std::ostream& os, const Matrix4& m) {
	return os << std::endl	<< "│ " << m.m4[0 ] << "\t" << m.m4[1 ] << "\t" << m.m4[2 ] << "\t" << m.m4[3 ] << " │" << std::endl
							<< "│ " << m.m4[4 ] << "\t" << m.m4[5 ] << "\t" << m.m4[6 ] << "\t" << m.m4[7 ] << " │" << std::endl
							<< "│ " << m.m4[8 ] << "\t" << m.m4[9 ] << "\t" << m.m4[10] << "\t" << m.m4[11] << " │" << std::endl
							<< "│ " << m.m4[12] << "\t" << m.m4[13] << "\t" << m.m4[14] << "\t" << m.m4[15] << " │" << std::endl;
}

// #include <cstring> // Для memcpy

// class Matrix4x4 {
// public:
// 	float m[16];

// 	Matrix4x4() {
// 		identity();
// 	}

// 	void identity() {
// 		std::memset(m, 0, sizeof(m));
// 		m[0] = 1.f;
// 		m[5] = 1.f;
// 		m[10] = 1.f;
// 		m[15] = 1.f;
// 	}

// 	// Умножение матриц
// 	Matrix4x4 operator*(const Matrix4x4& other) const {
// 		Matrix4x4 result;
// 		for (int row = 0; row < 4; ++row) {
// 			for (int col = 0; col < 4; ++col) {
// 				result.m[col + row * 4] = 0;
// 				for (int k = 0; k < 4; ++k) {
// 					result.m[col + row * 4] += m[k + row * 4] * other.m[col + k * 4];
// 				}
// 			}
// 		}
// 		return result;
// 	}

// 	// Умножение матрицы на вектор (предполагается, что w = 1)
// 	Vector3 transformPoint(const Vector3& v) const {
// 		float x = m[0]*v.x + m[4]*v.y + m[8]*v.z + m[12];
// 		float y = m[1]*v.x + m[5]*v.y + m[9]*v.z + m[13];
// 		float z = m[2]*v.x + m[6]*v.y + m[10]*v.z + m[14];
// 		float w = m[3]*v.x + m[7]*v.y + m[11]*v.z + m[15];

// 		if (w != 0 && w != 1) {
// 			x /= w; y /= w; z /= w;
// 		}
// 		return Vector3(x, y, z);
// 	}

// 	// Создать матрицу вращения из кватерниона
// 	static Matrix4x4 fromQuaternion(const Quaternion& q) {
// 		Matrix4x4 mat;
// 		float xx = q.x * q.x;
// 		float yy = q.y * q.y;
// 		float zz = q.z * q.z;
// 		float xy = q.x * q.y;
// 		float xz = q.x * q.z;
// 		float yz = q.y * q.z;
// 		float wx = q.w * q.x;
// 		float wy = q.w * q.y;
// 		float wz = q.w * q.z;

// 		mat.m[0] = 1.0f - 2.0f * (yy + zz);
// 		mat.m[1] = 2.0f * (xy + wz);
// 		mat.m[2] = 2.0f * (xz - wy);
// 		mat.m[3] = 0.0f;

// 		mat.m[4] = 2.0f * (xy - wz);
// 		mat.m[5] = 1.0f - 2.0f * (xx + zz);
// 		mat.m[6] = 2.0f * (yz + wx);
// 		mat.m[7] = 0.0f;

// 		mat.m[8] = 2.0f * (xz + wy);
// 		mat.m[9] = 2.0f * (yz - wx);
// 		mat.m[10] = 1.0f - 2.0f * (xx + yy);
// 		mat.m[11] = 0.0f;

// 		mat.m[12] = 0.0f;
// 		mat.m[13] = 0.0f;
// 		mat.m[14] = 0.0f;
// 		mat.m[15] = 1.0f;

// 		return mat;
// 	}
// };



// struct Matrix4x4 {
// 	float m[4][4] = {0};

// 	static Matrix4x4 identity() {
// 		Matrix4x4 r;
// 		for(int i=0; i<4; i++) r.m[i][i] = 1.0f;
// 		return r;
// 	}

// 	static Matrix4x4 perspective(float fovRad, float aspect, float nearZ, float farZ) {
// 		Matrix4x4 r = {};
// 		float f = 1.0f / std::tan(fovRad / 2.0f);
// 		r.m[0][0] = f / aspect;
// 		r.m[1][1] = f;
// 		r.m[2][2] = (farZ + nearZ) / (nearZ - farZ);
// 		r.m[2][3] = (2 * farZ * nearZ) / (nearZ - farZ);
// 		r.m[3][2] = -1;
// 		return r;
// 	}

// 	static Matrix4x4 lookAt(const Vector3& eye, const Vector3& target, const Vector3& up) {
// 		Vector3 f = (target - eye).normalized();
// 		Vector3 s = f.cross(up).normalized();
// 		Vector3 u = s.cross(f);

// 		Matrix4x4 r = identity();
// 		r.m[0][0] = s.x; r.m[0][1] = s.y; r.m[0][2] = s.z; r.m[0][3] = -s.dot(eye);
// 		r.m[1][0] = u.x; r.m[1][1] = u.y; r.m[1][2] = u.z; r.m[1][3] = -u.dot(eye);
// 		r.m[2][0] = -f.x; r.m[2][1] = -f.y; r.m[2][2] = -f.z; r.m[2][3] = f.dot(eye);
// 		return r;
// 	}
// };

// struct Camera {
// 	Vector3 position;
// 	Quaternion rotation;
// 	float fov, aspect, nearPlane, farPlane;

// 	Camera(float aspectRatio)
// 		: position(0,0,0), rotation(), fov(70.0f * M_PI/180.0f), aspect(aspectRatio),
// 		  nearPlane(0.1f), farPlane(100.0f) {}

// 	Matrix4x4 getViewMatrix() const {
// 		Vector3 forward = rotation.rotate({0,0,-1});
// 		Vector3 up = rotation.rotate({0,1,0});
// 		return Matrix4x4::lookAt(position, position + forward, up);
// 	}

// 	Matrix4x4 getProjectionMatrix() const {
// 		return Matrix4x4::perspective(fov, aspect, nearPlane, farPlane);
// 	}
// };
