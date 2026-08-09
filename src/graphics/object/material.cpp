#include <algorithm>
#include <filesystem>
#include "material.hpp"

Material::Material() {};

Material::Material(const NewMtl& m, const std::filesystem::path& dir)
{
    //------------------------------------------------------------------------
    // Surface
    //------------------------------------------------------------------------

    albedo = {
        m.Kd.x,
        m.Kd.y,
        m.Kd.z,
        m.d
    };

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

    //------------------------------------------------------------------------
    // PBR
    //------------------------------------------------------------------------

    opacity = m.d;
    indexOfRefraction = m.Ni;
    illumModel = m.illum;

    // OBJ stores Phong shininess (Ns).
    // Convert it to an approximate GGX roughness.
    roughness = std::sqrt(2.f / (m.Ns + 2.f));
    roughness = std::clamp(roughness, 0.02f, 1.f);

    //------------------------------------------------------------------------
    // Textures
    //------------------------------------------------------------------------

    if (!m.map_Kd.empty())
        albedoMap = new Texture((dir / m.map_Kd).c_str());

    //------------------------------------------------------------------------
    // Material classification
    //------------------------------------------------------------------------

    // materialType = classify(m);
}

Material::~Material()
{
    delete albedoMap;
    delete emissionMap;

    delete metalnessMap;
    delete roughnessMap;
    delete opacityMap;
    delete ambientOcclusionMap;

    delete indexOfRefractionMap;
    delete heightMap;
    delete normalMap;
}

// Material::Material(const NewMtl& m, const std::filesystem::path dir)
// {
// 	albedo = {
// 		m.Kd.x,
// 		m.Kd.y,
// 		m.Kd.z,
// 		m.d
// 	};

// 	emissive = {0.f, 0.f, 0.f, 1.f};

// 	specular = {
// 		m.Ks.x,
// 		m.Ks.y,
// 		m.Ks.z,
// 		1.f
// 	};

// 	transmission = {
// 		m.Tf.x,
// 		m.Tf.y,
// 		m.Tf.z,
// 		1.f
// 	};

// 	opacity = m.d;
// 	ior = m.Ni;
// 	illum = m.illum;

// 	metalness = 0.f;
// 	ao = 1.f;

// 	roughness = std::sqrt(2.f / (m.Ns + 2.f));
// 	roughness = std::clamp(roughness, 0.02f, 1.f);

// 	height = 0.f;

// 	std::filesystem::path filePath = dir / m.map_Kd;
// 	albedoMap = new Texture(filePath.c_str());	// map_Kd
// 	opacityMap = nullptr;   // map_d
// 	normalMap = nullptr;	// bump / map_Bump

// 	emissiveMap = nullptr;
// 	metalnessMap = nullptr;
// 	roughnessMap = nullptr;
// 	aoMap = nullptr;
// 	iorMap = nullptr;
// 	heightMap = nullptr;

// 	materialType = classify (m);
// }

// Material::~Material()
// {
// 	delete albedoMap;
// 	albedoMap = nullptr;
// 	delete emissiveMap;
// 	emissiveMap = nullptr;

// 	delete metalnessMap;
// 	metalnessMap = nullptr;
// 	delete roughnessMap;
// 	roughnessMap = nullptr;
// 	delete opacityMap;
// 	opacityMap = nullptr;
// 	delete aoMap;
// 	aoMap = nullptr;

// 	delete iorMap;
// 	iorMap = nullptr;
// 	delete heightMap;
// 	heightMap = nullptr;
// 	delete normalMap;
// 	normalMap = nullptr;
// }
