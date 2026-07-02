#pragma once

#include <string>
#include "flags.hpp"

/*
 Illumination    Properties that are turned on in the 
 model           Property Editor
 
 0		Color on and Ambient off
 1		Color on and Ambient on
 2		Highlight on
 3		Reflection on and Ray trace on
 4		Transparency: Glass on
 		Reflection: Ray trace on
 5		Reflection: Fresnel on and Ray trace on
 6		Transparency: Refraction on
 		Reflection: Fresnel off and Ray trace on
 7		Transparency: Refraction on
 		Reflection: Fresnel on and Ray trace on
 8		Reflection on and Ray trace off
 9		Transparency: Glass on
 		Reflection: Ray trace off
 10		Casts shadows onto invisible surfaces
*/
enum class MtlIllumFlags : flags_t
{
    ColorOn                    = 1u << 0,
    AmbientOn                  = 1u << 1,
    HighlightOn                = 1u << 2,
    ReflectionOn               = 1u << 3,
    RayTraceOn                 = 1u << 4,
    TransparencyGlassOn        = 1u << 5,
    ReflectionFresnelOn        = 1u << 6,
    TransparencyRefractionOn   = 1u << 7,
    RayTraceOff                = 1u << 8,   // Not implemented
    ShadowOnInvisible          = 1u << 9
};

enum class MaterialFlags : flags_t
{
    HasKa     = 1u << 0,
    HasKd     = 1u << 1,
    HasKs     = 1u << 2,
    HasTf     = 1u << 3,

    HasNs     = 1u << 4,
    HasNi     = 1u << 5,
    HasD      = 1u << 6,

    HasIllum  = 1u << 7,

    HasMapKa  = 1u << 8,
    HasMapKd  = 1u << 9,
    HasMapKs  = 1u << 10,
    HasMapD   = 1u << 11,
    HasBump   = 1u << 12
};

class MTL
{
private:
public:
	Flags flags = 0;
	std::string name;

    float Ka[3] = {0.0f, 0.0f, 0.0f};
    float Kd[3] = {0.8f, 0.8f, 0.8f};
    float Ks[3] = {0.0f, 0.0f, 0.0f};
    float Tf[3] = {1.0f, 1.0f, 1.0f};

    float Ns = 0.0f;
    float Ni = 1.0f;
    float d  = 1.0f;

    Flags illum = 2;

    std::string map_Ka;
    std::string map_Kd;
    std::string map_Ks;
    std::string map_d;
    std::string bump;
};
