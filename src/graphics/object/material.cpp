#include "material.hpp"
#include <algorithm>

Material::Material() {};

Material::Material(const NewMtl& m)
{
    albedo = {
        m.Kd.x,
        m.Kd.y,
        m.Kd.z,
        m.d
    };

    emissive = {0.f, 0.f, 0.f, 1.f};

    specular = {
        m.Ks.x,
        m.Ks.y,
        m.Ks.z,
        1.f
    };

    transmission = {
        m.Tf.x,
        m.Tf.y,
        m.Tf.z,
        1.f
    };

    opacity = m.d;
    ior = m.Ni;
    illum = m.illum;

    metalness = 0.f;
    ao = 1.f;

    roughness = std::sqrt(2.f / (m.Ns + 2.f));
    roughness = std::clamp(roughness, 0.02f, 1.f);

    height = 0.f;

    albedoMap = nullptr;    // map_Kd
    opacityMap = nullptr;   // map_d
    normalMap = nullptr;    // bump / map_Bump

    emissiveMap = nullptr;
    metalnessMap = nullptr;
    roughnessMap = nullptr;
    aoMap = nullptr;
    iorMap = nullptr;
    heightMap = nullptr;
}

Material::~Material()
{
	delete albedoMap;
	albedoMap = nullptr;
	delete emissiveMap;
	emissiveMap = nullptr;

	delete metalnessMap;
	metalnessMap = nullptr;
	delete roughnessMap;
	roughnessMap = nullptr;
	delete opacityMap;
	opacityMap = nullptr;
	delete aoMap;
	aoMap = nullptr;

	delete iorMap;
	iorMap = nullptr;
	delete heightMap;
	heightMap = nullptr;
	delete normalMap;
	normalMap = nullptr;
}
