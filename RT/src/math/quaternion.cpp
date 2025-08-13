#include <cmath>
#include <iostream>

class Quaternion {
public:
    float w, x, y, z;

    Quaternion() : w(1), x(0), y(0), z(0) {}
    Quaternion(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}

    // Создать кватернион из оси и угла (в радианах)
    static Quaternion fromAxisAngle(const Vector3& axis, float angleRad) {
        float halfAngle = angleRad * 0.5f;
        float s = std::sin(halfAngle);
        return Quaternion(std::cos(halfAngle), axis.x * s, axis.y * s, axis.z * s);
    }

    // Нормализация
    Quaternion normalize() const {
        float len = std::sqrt(w*w + x*x + y*y + z*z);
        return Quaternion(w / len, x / len, y / len, z / len);
    }

    // Умножение кватернионов (композиция вращений)
    Quaternion operator*(const Quaternion& q) const {
        return Quaternion(
            w*q.w - x*q.x - y*q.y - z*q.z,
            w*q.x + x*q.w + y*q.z - z*q.y,
            w*q.y - x*q.z + y*q.w + z*q.x,
            w*q.z + x*q.y - y*q.x + z*q.w
        );
    }

    // Поворот вектора с помощью кватерниона
    Vector3 rotate(const Vector3& v) const {
        Quaternion qv(0, v.x, v.y, v.z);
        Quaternion qConj(w, -x, -y, -z);
        Quaternion res = (*this) * qv * qConj;
        return Vector3(res.x, res.y, res.z);
    }
};
