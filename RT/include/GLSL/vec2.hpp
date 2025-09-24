#pragma once

class vec2
{
private:
public:
	float x, y;

	CUDA_HOST CUDA_DEVICE inline vec2() :
		x(0.f), y(0.f)
	{};
	CUDA_HOST CUDA_DEVICE inline vec2(float _x, float _y) :	// initializes a vec2 with 2 floats
		x(_x), y(_y)
	{};
	// CUDA_HOST CUDA_DEVICE inline vec2(vec3 v) :	// drops the third component of a vec3
	// 	x(v.x), y(v.y)
	// {};
	CUDA_HOST CUDA_DEVICE inline ~vec2() {};

	inline float& operator[](int idx) {
		switch (idx)
		{
		case 0:
				return this->x;
			break;
		case 1:
				return this->y;
			break;
		default:
				return this->y;
			break;
		}
	}

	inline bool operator==(const vec2& other) const {
		return std::fabs(this->x - other.x) < FLT_EPSILON &&
			std::fabs(this->y - other.y) < FLT_EPSILON;
	}

	inline bool operator!=(const vec2& other) const {
			return !(*this == other);
	}

	inline vec2& operator=(const vec2& other) {
		if (this == &other)
			return *this;
		this->x = other.x;
		this->y = other.y;
	}

	inline vec2 operator+(const vec2& other) const {
		return vec2(this->x + other.x, this->y + other.y);
	}

	inline vec2 operator-(const vec2& other) const {
		return vec2(this->x - other.x, this->y - other.y);
	}

	inline vec2 operator*(const vec2& other) const {
		return vec2(this->x * other.x, this->y * other.y);
	}

	inline vec2 operator/(const vec2& other) const {
		return vec2(this->x / other.x, this->y / other.y);
	}

	inline vec2 operator+(const float scalar) const {
		return vec2(this->x + scalar, this->y + scalar);
	}

	inline vec2 operator-(const float scalar) const {
		return vec2(this->x - scalar, this->y - scalar);
	}

	inline vec2 operator*(const float scalar) const {
		return vec2(this->x * scalar, this->y * scalar);
	}

	inline vec2 operator/(const float scalar) const {
		return vec2(this->x / scalar, this->y / scalar);
	}
	
	inline vec2 operator-() const {
		return vec2(-this->x, -this->y);
	}

	class mat2;
	inline vec2 operator*(const mat2 m) const;
};
