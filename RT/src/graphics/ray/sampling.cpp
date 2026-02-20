#include "sampling.hpp"
#include <cmath>
#include <cstdlib>

glsl::vec4 cosineSampleHemisphere(const glsl::vec4& N) {
	float r1 = random01();
    float r2 = random01();

    float phi = 2.f * M_PIf * r2;
    float cosTheta = sqrtf(1.f - r1);
    float sinTheta = sqrtf(r1);

    // координаты в локальной полусфере
    float x = cosf(phi) * sinTheta;
    float y = sinf(phi) * sinTheta;
    float z = cosTheta;

    glsl::vec4 sampleDir(x, y, z, 0.f);

    // строим локальную систему координат вокруг N

	glsl::vec3 tangent_, bitangent_;
    if (fabs(N.x) > .1f)
        tangent_ = glsl::normalize(glsl::cross(glsl::vec3(0,1,0), N));
    else
        tangent_ = glsl::normalize(glsl::cross(glsl::vec3(1,0,0), N));
	
    bitangent_ = glsl::cross(N, tangent_);

	glsl::vec4 tangent = glsl::vec4(tangent_, 0.f);
	glsl::vec4 bitangent = glsl::vec4(bitangent_, 0.f);

    // преобразуем в world space
    glsl::vec4 worldDir =
        tangent * sampleDir.x +
        bitangent * sampleDir.y +
        N * sampleDir.z;

    return normalize(worldDir);
}

float random01() {
	return static_cast<float>(rand()) / RAND_MAX;
}
