#pragma once



/*
| Карта                                | Каналы | Диапазон хранения            | Интерпретация при рендере                               |
| ------------------------------------ | ------ | ---------------------------- | ------------------------------------------------------- |
| **Albedo / BaseColor**               | RGB    | \[0..1] (sRGB)               | Чистый цвет поверхности, без теней и бликов             |
| **Normal Map**                       | RGB    | \[0..1]                      | После декодирования → **\[-1..1]** (вектор нормали)     |
| **Roughness**                        | 1      | \[0..1]                      | 0 = зеркало, 1 = матовый                                |
| **Metalness**                        | 1      | \[0..1] (обычно бинарно 0/1) | 0 = диэлектрик, 1 = металл                              |
| **Specular**                         | RGB/1  | \[0..1]                      | Цвет/интенсивность блика (устар. для PBR)               |
| **Height (Displacement / Parallax)** | 1      | \[0..1]                      | Отн. высота, умножается на scale → может стать \[-h..h] |
| **Opacity (Transparency)**           | 1      | \[0..1]                      | 0 = прозрачный, 1 = непрозрачный                        |
| **Ambient Occlusion (AO)**           | 1      | \[0..1]                      | 0 = тень, 1 = освещено                                  |
| **Refraction / IOR Map**             | 1      | \[0..1]                      | Конвертируется в IOR диапазон (напр. 1.0–2.5)           |
| **Emissive**                         | RGB    | \[0..1] (или >1 в HDR)       | Цвет свечения, может быть ярче 1 в HDR                  |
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

Roughness
--------------------------------------------------------------------------

#3 Grayscale (0..1)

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

// struct alignas(16) material_RGB {
// 	union {
// 		float rgb[3];
// 		struct { float r, g, b; };
// 	};

// 	material_RGB() : r(0), g(0), b(0) {}
// 	material_RGB(float _r, float _g, float _b)
// 		: r(_r), g(_g), b(_b) {}
// };

struct alignas(16) material_RGBA {
	union {
		float rgba_4[4];
		struct { float r, g, b, a; };
	};

	material_RGBA() : r(0), g(0), b(0), a(1.0f) {}
	material_RGBA(float _r, float _g, float _b, float _a = 1.0f)
		: r(_r), g(_g), b(_b), a(_a) {}
};

class Material
{
private:
public:
	material_RGBA albedo;
	float normal;
	float roughness;
	float metalness;
	float specular;
	float height;
	float opacity;
	float ambient_occlusion;
	float refraction;
	float emissive;

	Material();
	~Material();
};
