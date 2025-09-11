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

class Material
{
private:
public:
	float albedo;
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
