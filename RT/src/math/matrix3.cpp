#include <cstring>
#include "matrix3.hpp"

void Matrix3::identity() {
	std::memset(m3, 0, sizeof(m3));
	m3[0] = m3[4] = m3[8] = 1.f;
}

#ifdef SSE4_1 // SSE4.1 version
	Matrix3 Matrix3::m3_mul_sse4_1(const Matrix3& other) const {
		Matrix3 result;

		// Load rows of "other" once (row-major, so contiguous in memory)
		const __m128 b0 = _mm_load_ps(&other.m3[0]);   // row 0
		const __m128 b1 = _mm_load_ps(&other.m3[3]);   // row 1
		const __m128 b2 = _mm_load_ps(&other.m3[6]);   // row 2

		// For each row of "this"
		for (int r = 0; r < 3; ++r) {
			// Load row r of this matrix
			__m128 arow = _mm_load_ps(&m3[r * 3]);

			// Broadcast each element of the row
			__m128 a0 = _mm_shuffle_ps(arow, arow, _MM_SHUFFLE(0,0,0,0));
			__m128 a1 = _mm_shuffle_ps(arow, arow, _MM_SHUFFLE(1,1,1,1));
			__m128 a2 = _mm_shuffle_ps(arow, arow, _MM_SHUFFLE(2,2,2,2));


			// Multiply-accumulate: res = a0*b0 + a1*b1 + a2*b2 + a3*b3
			__m128 res = _mm_mul_ps(a0, b0);
			res = _mm_add_ps(res, _mm_mul_ps(a1, b1));
			res = _mm_add_ps(res, _mm_mul_ps(a2, b2));

			// Store result row
			_mm_store_ps(&result.m3[r * 3], res);
		}

		return result;
	}
	
	// Vector4 Matrix3::v4_mul_sse4_1(const Vector4& v) const {

	// }
	
	// Vector3 Matrix3::v3_mul_sse4_1(const Vector3& v, const float w) const {

	// }
#endif

// clear C++ version
Matrix3 Matrix3::m3_mul_cpp(const Matrix3& other) const {
	Matrix3 result;
	for (int row = 0; row < 3; ++row) {
		for (int col = 0; col < 3; ++col) {
			for (int k = 0; k < 3; ++k) {
				result.m3[col + row * 3] += m3[k + row * 3] * other.m3[col + k * 3];
			}
		}
	}
	return result;
}
	
// Vector4 Matrix3::v4_mul_cpp(const Vector4& v) const {

// }
	
// Vector3 Matrix3::v3_mul_cpp(const Vector3& v, const float w) const {

// }

Matrix3 Matrix3::operator*(const Matrix3& other) const {
	#ifdef SSE4_1
	   	return m3_mul_sse4_1(other);
	#else
	   	return m3_mul_cpp(other);
	#endif
}

// Vector4 Matrix3::operator*(const Vector4& v4) const {
// 	#ifdef SSE4_1
// 	   	return v4_mul_sse4_1(v4);
// 	#else
// 	   	return v4_mul_cpp(v4);
// 	#endif
// }

// Vector3 Matrix3::operator*(const Vector3& v3) const {
// 	#ifdef SSE4_1
// 	   	return v3_mul_sse4_1(v3);
// 	#else
// 	   	return v3_mul_cpp(v3);
// 	#endif
// }

float& Matrix3::operator()(int row, int col){
	return m3[row * 4 + col];
}

std::ostream& operator<<(std::ostream& os, const Matrix3& m) {
	return os << std::endl	<< "│ " << m.m3[0] << "\t" << m.m3[1] << "\t" << m.m3[2] << " │" << std::endl
							<< "│ " << m.m3[3] << "\t" << m.m3[4] << "\t" << m.m3[5] << " │" << std::endl
							<< "│ " << m.m3[6] << "\t" << m.m3[7] << "\t" << m.m3[8] << " │" << std::endl;
}

// #include <cstring> // Для memcpy

// class Matrix3x4 {
// public:
// 	float m[16];

// 	Matrix3x4() {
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
// 	Matrix3x4 operator*(const Matrix3x4& other) const {
// 		Matrix3x4 result;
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
// 	static Matrix3x4 fromQuaternion(const Quaternion& q) {
// 		Matrix3x4 mat;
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



// struct Matrix3x4 {
// 	float m[4][4] = {0};

// 	static Matrix3x4 identity() {
// 		Matrix3x4 r;
// 		for(int i=0; i<4; i++) r.m[i][i] = 1.0f;
// 		return r;
// 	}

// 	static Matrix3x4 perspective(float fovRad, float aspect, float nearZ, float farZ) {
// 		Matrix3x4 r = {};
// 		float f = 1.0f / std::tan(fovRad / 2.0f);
// 		r.m[0][0] = f / aspect;
// 		r.m[1][1] = f;
// 		r.m[2][2] = (farZ + nearZ) / (nearZ - farZ);
// 		r.m[2][3] = (2 * farZ * nearZ) / (nearZ - farZ);
// 		r.m[3][2] = -1;
// 		return r;
// 	}

// 	static Matrix3x4 lookAt(const Vector3& eye, const Vector3& target, const Vector3& up) {
// 		Vector3 f = (target - eye).normalized();
// 		Vector3 s = f.cross(up).normalized();
// 		Vector3 u = s.cross(f);

// 		Matrix3x4 r = identity();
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

// 	Matrix3x4 getViewMatrix() const {
// 		Vector3 forward = rotation.rotate({0,0,-1});
// 		Vector3 up = rotation.rotate({0,1,0});
// 		return Matrix3x4::lookAt(position, position + forward, up);
// 	}

// 	Matrix3x4 getProjectionMatrix() const {
// 		return Matrix3x4::perspective(fov, aspect, nearPlane, farPlane);
// 	}
// };
