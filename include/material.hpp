#pragma once

/*
| Карта									| Каналы | Диапазон хранения			| Интерпретация при рендере									|
| ------------------------------------- | ------ | ---------------------------- | --------------------------------------------------------- |
| **Albedo / BaseColor**				| RGB	 | \[0..1] (sRGB)				| Чистый цвет поверхности, без теней и бликов				|
| **Normal Map**						| RGB	 | \[0..1]						| После декодирования → **\[-1..1]** (вектор нормали)		|
| **Roughness**							| 1		 | \[0..1]						| 0 = зеркало, 1 = матовый									|
| **Metalness**							| 1		 | \[0..1] (обычно бинарно 0/1) | 0 = диэлектрик, 1 = металл								|
| **Specular**							| RGB/1	 | \[0..1]						| Цвет/интенсивность блика (устар. для PBR)					|
| **Height (Displacement / Parallax)**	| 1		 | \[0..1]						| Отн. высота, умножается на scale → может стать \[-h..h]	|
| **Opacity (Transparency)**			| 1		 | \[0..1]						| 0 = прозрачный, 1 = непрозрачный							|
| **Ambient Occlusion (AO)**			| 1		 | \[0..1]						| 0 = тень, 1 = освещено									|
| **Refraction / IOR Map**				| 1		 | \[0..1]						| Конвертируется в IOR диапазон (напр. 1.0–2.5)				|
| **Emissive**							| RGB	 | \[0..1] (или >1 в HDR)		| Цвет свечения, может быть ярче 1 в HDR					|
*/

/*
🗺️ Metalness Workflow Texture Maps

#1 Albedo (Base Color)

RGB (0..1)

Pure color of the surface, no lighting information baked in.

For metals: defines the specular tint (e.g. gold, copper).

For non-metals: defines the diffuse color (e.g. wood, plastic).

🚫 Should not include shadows, highlights, or AO baked in.
--------------------------------------------------------------------------

#2 Metalness (Metallic)

Grayscale (0..1)

0 → Dielectric (plastic, wood, stone, skin, etc.)

1 → Metal (iron, gold, aluminum, etc.)

⚠️ Typically binary, but grayscale is used for dirt, rust, or blends.

--------------------------------------------------------------------------

#3 Roughness
Grayscale (0..1)

0 → Perfectly smooth (sharp mirror reflection).

1 → Fully rough (diffuse reflection, very blurry).

Controls microfacet scattering.
--------------------------------------------------------------------------

#4 Normal Map

RGB

Encodes per-pixel surface orientation.

Used instead of bump for real-time.
--------------------------------------------------------------------------

#5 Ambient Occlusion (AO)

Grayscale (0..1)

Darkens indirect light in crevices and contact shadows.

Often multiplied in the shader with diffuse/indirect lighting.
--------------------------------------------------------------------------

#6 Height (optional)

Grayscale

Used for parallax mapping or tessellation/displacement.
--------------------------------------------------------------------------

#7 Opacity / Alpha (optional)

Grayscale or single channel from Albedo’s alpha.

0 → fully transparent

1 → fully opaque
--------------------------------------------------------------------------

#8 Emissive

RGB

Defines parts of the material that glow regardless of lighting.

Example: LEDs, lava cracks, neon signs.
--------------------------------------------------------------------------

#9 🔮 Extra (depending on engine/renderer)

Cavity Map → enhances small-scale AO.

Clearcoat + Clearcoat Roughness → second reflection layer (car paint, varnish).

Sheen → cloth/fabric fresnel effect.

Transmission → thin translucency (glass, thin plastic).
*/

#include "texture.hpp"
#include "GLSL/glsl.hpp"
#include "color.hpp"

enum HitObject {HIT_INFINITY, HIT_PLANE, HIT_SHAPE, HIT_LIGHT};

struct NewMtl
{
	std::string name;

	glsl::vec3 Ka;
	glsl::vec3 Kd;
	glsl::vec3 Ks;
	glsl::vec3 Tf;

	float Ns;
	float Ni;
	float d;
	
	int illum;

	std::string map_Ka;
	std::string map_Kd;
	std::string map_Ks;
	std::string map_d;
	
	std::string bump;
	std::string map_Bump;

	void reset()
	{
		name.clear();

		Ka = {0.0f, 0.0f, 0.0f};
		Kd = {1.0f, 1.0f, 1.0f};
		Ks = {0.0f, 0.0f, 0.0f};
		Tf = {1.0f, 1.0f, 1.0f};

		Ns = 0.0f;
		Ni = 1.0f;
		d = 1.0f;
		
		illum = 2;

		map_Ka.clear();
		map_Kd.clear();
		map_Ks.clear();
		map_d.clear();
		
		bump.clear();
		map_Bump.clear();
	}
};

enum MaterialType {DIFFUSE, METAL, MIRROR, GLASS, EMISSIVE};

inline MaterialType classify(const NewMtl& m)
{
    float kd = glsl::length(m.Kd);
    float ks = glsl::length(m.Ks);

    // Прозрачность
    if (m.d < 0.99f || m.Ni > 1.01f || glsl::length(m.Tf - glsl::vec3(1.0f)) > 0.01f)
    {
        return MaterialType::GLASS;
    }

    // Очень сильный specular + очень высокий Ns
    if (ks > 1.0f && m.Ns > 500.0f)
    {
        return MaterialType::MIRROR;
    }

    // Сильный specular, мало diffuse
    if (ks > kd && ks > 0.5f)
    {
        return MaterialType::METAL;
    }

    return MaterialType::DIFFUSE;
}

/**
 * @class Material
 * @brief Describes the optical and physical properties of a surface.
 *
 * A Material defines how a surface interacts with light after a ray-object
 * intersection. Depending on its type, a material may reflect, absorb,
 * transmit or emit light. The renderer uses these parameters to evaluate
 * the corresponding BRDF/BTDF model and to continue path tracing.
 *
 * The class supports the following material models:
 *   - Diffuse (Lambertian reflection)
 *   - Mirror (ideal specular reflection)
 *   - Metal (conductive reflection)
 *   - Glass (refraction and Fresnel reflection)
 *
 * In addition to surface properties, a material may be self-emissive,
 * allowing any object to act as an area light source without requiring
 * a dedicated light object.
 *
 * Emissive materials distinguish between:
 *   - visibleIntensity  : brightness when the material is viewed directly;
 *   - lightingIntensity : energy emitted into the scene during global
 *                         illumination calculations.
 *
 * This separation makes it possible to create visually bright materials
 * (e.g. LED displays or fluorescent paint) without forcing them to emit
 * the same amount of physical light into the scene.
 *
 * Most material parameters may optionally be overridden by texture maps,
 * allowing spatial variation of surface properties such as albedo,
 * roughness, metalness, opacity and normals.
 *
 * Material instances can be constructed directly or loaded from a
 * Wavefront MTL file. During import, legacy Phong parameters are converted
 * into the renderer's physically based representation whenever possible.
 *
 * All color values are stored in linear color space.
 */
class Material
{
public:
	//------------------------------------------------------------------------
	// Material type
	//------------------------------------------------------------------------

	MaterialType materialType = DIFFUSE;        // Shading model (Diffuse, Mirror, Metal, Glass...)

	//------------------------------------------------------------------------
	// Surface properties
	//------------------------------------------------------------------------

	Colorf albedo {1.f, 1.f, 1.f, 1.f};         // Base color (linear RGB), alpha ignored
	Colorf specular {0.04f, 0.04f, 0.04f, 1.f}; // Specular reflectance (F0)
	Colorf transmission {0.f, 0.f, 0.f, 1.f};  // Transmission tint

	//------------------------------------------------------------------------
	// Light emission
	//------------------------------------------------------------------------

	Colorf visibleEmission {0.f, 0.f, 0.f, 1.f};   // Visible when the camera ray hits the light source
	Colorf lightingEmission {0.f, 0.f, 0.f, 1.f};  // Emitted into the scene during light transport

	float emissionIntensity = 1.f;                 // Intensity multiplier
	float emissionExponent = 1.f;                  // Angular falloff (1 = Lambert, >1 = directional)

	//------------------------------------------------------------------------
	// Physically Based Rendering (PBR)
	//------------------------------------------------------------------------

	float metalness = 0.f;                      // [0..1] Metalness
	float roughness = 0.5f;                     // [0..1] Surface roughness
	float opacity = 1.f;                        // [0..1] Opacity
	float ambientOcclusion = 1.f;               // Ambient occlusion multiplier

	float indexOfRefraction = 1.5f;             // Index of refraction (IOR)

	//------------------------------------------------------------------------
	// Geometry
	//------------------------------------------------------------------------

	float heightScale = 0.f;                    // Height / displacement scale

	//------------------------------------------------------------------------
	// Rendering
	//------------------------------------------------------------------------

	bool doubleSided = false;                   // Render both sides of the surface

	int illumModel = 2;                         // OBJ/MTL illumination model (legacy)

	//------------------------------------------------------------------------
	// Reserved
	//------------------------------------------------------------------------

	float reserved0 = 0.f;
	float reserved1 = 0.f;

	//------------------------------------------------------------------------
	// Texture maps
	//------------------------------------------------------------------------

	Texture* albedoMap = nullptr;               // Base color
	Texture* emissionMap = nullptr;             // Emission

	Texture* metalnessMap = nullptr;            // Metalness
	Texture* roughnessMap = nullptr;            // Roughness
	Texture* opacityMap = nullptr;              // Opacity
	Texture* ambientOcclusionMap = nullptr;     // Ambient occlusion

	Texture* indexOfRefractionMap = nullptr;    // IOR
	Texture* heightMap = nullptr;               // Height / displacement
	Texture* normalMap = nullptr;               // Tangent-space normal map

public:
    Material();
    Material(const NewMtl&, const std::filesystem::path&);
    virtual ~Material();
};

/*
class Material
{
private:
public:
	MaterialType materialType = DIFFUSE;
	Colorf albedo {1.f,1.f,1.f,1.f};	// linear RGBA, A = opacity optionally;
	Colorf emissive {0.f,0.f,0.f,1.f};

	Colorf specular {0.04f, 0.04f, 0.04f, 1.f};	// F0 / specular color
	Colorf transmission {0.f, 0.f, 0.f, 1.f};	// from Tf, optional
	int illum = 2;								// optional

	float metalness	= 0.f;	// [0..1]
	float roughness	= .5f;	// [0..1]
	float opacity	= 1.f;	// [0..1]
	float ao		= 1.f;	// Ambient Occlusion multiplier [0..1]
	
	float ior		= 1.f;	// index of refraction (1.0 = air), typical glass ~1.5
	float height	= 0.f;	// displacement / parallax scale
	float padding0	= 0.f;
	float padding1	= 0.f;
	
	// Texture maps (nullptr if not used)
	Texture* albedoMap		= nullptr;
	Texture* emissiveMap	= nullptr;

	Texture* metalnessMap	= nullptr;
	Texture* roughnessMap	= nullptr;
	Texture* opacityMap		= nullptr;
	Texture* aoMap			= nullptr;
	
	Texture* iorMap			= nullptr;
	Texture* heightMap		= nullptr;
	Texture* normalMap		= nullptr;

	Material();
	Material(const NewMtl&, const std::filesystem::path);
	virtual ~Material();
};
*/