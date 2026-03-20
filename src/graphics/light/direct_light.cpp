#include "direct_light.hpp"


DirectLight::DirectLight(size_t& id_) : Light(id_)
{
	this->type = ObjectType::DIRECT;
}

DirectLight::~DirectLight()
{}
