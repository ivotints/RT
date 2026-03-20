#include "parallel_light.hpp"


ParallelLight::ParallelLight(size_t& id_) : Light(id_)
{
	this->type = ObjectType::PARALLEL;
}

ParallelLight::~ParallelLight()
{}
