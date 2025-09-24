#pragma once

class vec3
{
private:
public:
	float x, y, z;

	CUDA_HOST CUDA_DEVICE inline vec3() :
		x(0.f), y(0.f), z(0.f)
	{};
	CUDA_HOST CUDA_DEVICE inline vec3(float _x, float _y, float _z) :
		x(_x), y(_y), z(_z)
	{};
	CUDA_HOST CUDA_DEVICE inline vec3(float val) :	// initializes each component of the vec3 with the float
		x(val), y(val), z(val)
	{};
	// CUDA_HOST CUDA_DEVICE inline vec3(vec4 v) :	// drops the fourth component of a vec4
	// 	x(v.x), y(v.y), z(v.z)
	// {};
	// CUDA_HOST CUDA_DEVICE inline vec3(vec2 v, float _z) :	// vec3.x = vec2.x, vec3.y = vec2.y, vec3.z = float
	// 	x(v.x), y(v.y), z(_z)
	// {};
	// CUDA_HOST CUDA_DEVICE inline vec3(float _x, vec2 v) :	// vec3.x = float, vec3.y = vec2.x, vec3.z = vec2.y
	// 	x(_x), y(v.x), z(v.y)
	// {};
	CUDA_HOST CUDA_DEVICE inline ~vec3() {};

	inline float& operator[](int idx) {
		switch (idx)
		{
		case 0:
				return this->x;
			break;
		case 1:
				return this->y;
			break;
		case 2:
				return this->z;
			break;
		default:
				return this->z;
			break;
		}
	}

	inline bool operator==(const vec3& other) const {
		return std::fabs(this->x - other.x) < FLT_EPSILON &&
			std::fabs(this->y - other.y) < FLT_EPSILON  &&
			std::fabs(this->z - other.z) < FLT_EPSILON;
	}
	
	inline bool operator!=(const vec3& other) const {
		return !(*this == other);
	}
	
	inline vec3& operator=(const vec3& other) {
		if (this == &other)
			return *this;
		this->x = other.x;
		this->y = other.y;
		this->z = other.z;
	}
	
	inline vec3 operator+(const vec3& other) const {
		return vec3(this->x + other.x, this->y + other.y, this->z + other.z);
	}
	
	inline vec3 operator-(const vec3& other) const {
		return vec3(this->x - other.x, this->y - other.y, this->z - other.z);
	}
	
	inline vec3 operator*(const vec3& other) const {
		return vec3(this->x * other.x, this->y * other.y, this->z * other.z);
	}

	inline vec3 operator/(const vec3& other) const {
		return vec3(this->x / other.x, this->y / other.y, this->z / other.z);
	}

	inline vec3 operator+(const float scalar) const {
		return vec3(this->x + scalar, this->y + scalar, this->z + scalar);
	}
	
	inline vec3 operator-(const float scalar) const {
		return vec3(this->x - scalar, this->y - scalar, this->z - scalar);
	}

	inline vec3 operator*(const float scalar) const {
		return vec3(this->x * scalar, this->y * scalar, this->z * scalar);
	}
	
	inline vec3 operator/(const float scalar) const {
		return vec3(this->x / scalar, this->y / scalar, this->z / scalar);
	}

	inline vec3 operator-() const {
		return vec3(-this->x, -this->y, -this->z);
	}
};
