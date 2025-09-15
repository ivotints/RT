#include "world.hpp"

World::World()
{
}

World::~World()
{
}

void World::setTransform()
{
	// Row 0 = i
	this->transform.m4[0] = this->basis.i.x;  this->transform.m4[1] = this->basis.i.y;  this->transform.m4[2] = this->basis.i.z;  this->transform.m4[3] = 0.f;
	// Row 1 = j
	this->transform.m4[4] = this->basis.j.x;  this->transform.m4[5] = this->basis.j.y;  this->transform.m4[6] = this->basis.j.z;  this->transform.m4[7] = 0.f;
	// Row 2 = k
	this->transform.m4[8] = this->basis.k.x;  this->transform.m4[9] = this->basis.k.y;  this->transform.m4[10] = this->basis.k.z; this->transform.m4[11] = 0.f;
	// Row 3 = p
	this->transform.m4[12] = this->basis.coord.x; this->transform.m4[13] = this->basis.coord.y; this->transform.m4[14] = this->basis.coord.z; this->transform.m4[15] = 1.f;
}

bool World::isChanged() {
	return this->changed;
}

void World::setChanged(bool b) {
	this->changed = b;
}
