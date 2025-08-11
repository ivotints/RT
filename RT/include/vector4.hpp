#pragma once

class Vector4
{
private:
public:
    float x = 0.f;
    float y = 0.f;
    float z = 0.f;
    float w = 0.f;
    
    Vector4();
    Vector4(float, float, float, float);
    Vector4(const Vector4 &);
    virtual ~Vector4();

    void setCoordinate(float, float, float, float);

    Vector4 &operator=(const Vector4 &);

    Vector4 operator+(const Vector4 &) const;
	Vector4 operator-(const Vector4 &) const;
	Vector4 operator*(float s) const;
	Vector4 operator/(float s) const;

	Vector4 &normalize();

	static float dot(const Vector4 &, const Vector4 &);

	static Vector4 cross(const Vector4 &, const Vector4 &);
};

std::ostream &operator<<(std::ostream &, const Vector4 &);