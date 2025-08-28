#include <cstring>
#include "matrix4.hpp"

Matrix4::Matrix4() {
	this->identity();
}

Matrix4::~Matrix4() {}

void Matrix4::identity() {
	std::memset(m4, 0, sizeof(m4));
	m4[0] = 1.f;
	m4[5] = 1.f;
	m4[10] = 1.f;
	m4[15] = 1.f;
}

#ifdef SSE4_1 // SSE4.1 version
	Matrix4 Matrix4::m4_mul_sse4_1(const Matrix4& m) const {

	}
	
	Vector4 Matrix4::v4_mul_sse4_1(const Vector4& v) const {

	}
	
	Vector3 Matrix4::v3_mul_sse4_1(const Vector3& v, const float w) const {

	}

// #elif defined(AVX2) // AVX2 version
// 	Matrix4 Matrix4::m4_mul_avx2(const Matrix4& m) const {
// 		__m256 a = _mm256_set_ps(0.0f, z, y, x, 0.0f, v.z, v.y, v.x);
// 		__m256 b = _mm256_set_ps(0.0f, z, y, x, 0.0f, v.z, v.y, v.x);
		
// 		union { __m128 m; float f[4]; } u;
// 		u.m = r;
// 		return Vector4(u.f[0], u.f[1], u.f[2], u.f[3]);
// 	}

// 	Vector4 Matrix4::v4_mul_avx2(const Vector4& v) const {

// 	}

// 	Vector3 Matrix4::v3_mul_avx2(const Vector3& v, const float w) const {

// 	}
	
#else // clear C++ version
	Matrix4 Matrix4::m4_mul_cpp(const Matrix4& m) const {

	}
	
	Vector4 Matrix4::v4_mul_cpp(const Vector4& v) const {

	}
	
	Vector3 Matrix4::v3_mul_cpp(const Vector3& v, const float w) const {

	}
#endif


Matrix4 Matrix4::operator*(const Matrix4& other) const {
	#ifdef SSE4_1
	   	return m4_mul_sse4_1(other);
	// #elif defined(AVX2)
	//    	return m4_mul_avx2(other);
	#else
	   	return m4_mul_cpp(other);
	#endif
}

Matrix4 Matrix4::operator*(const Matrix4& other) const {
	#ifdef SSE4_1
	   	return m4_mul_sse4_1(other);
	// #elif defined(AVX2)
	//    	return m4_mul_avx2(other);
	#else
	   	return m4_mul_cpp(other);
	#endif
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
