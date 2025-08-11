#pragma once

class Vector3 {
public:
	float x = 0.f;
	float y = 0.f;
	float z = 0.f;

	Vector3();
	Vector3(float, float, float);
	Vector3(const Vector3 &);
    virtual ~Vector3();

	void setCoordinate(float, float, float);

	Vector3 &operator=(const Vector3 &);

	Vector3 operator+(const Vector3 &) const;
	Vector3 operator-(const Vector3 &) const;
	Vector3 operator*(float s) const;
	Vector3 operator/(float s) const;

	Vector3 &normalize();

	static float dot(const Vector3 &, const Vector3 &);

	static Vector3 cross(const Vector3 &, const Vector3 &);
};

std::ostream &operator<<(std::ostream &, const Vector3 &);