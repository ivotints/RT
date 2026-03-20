#include "ambiance_light.hpp"


AmbianceLight::AmbianceLight(size_t& id_) : Light(id_)
{
	this->type = ObjectType::AMBIANCE;
}

AmbianceLight::~AmbianceLight()
{}
