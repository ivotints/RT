#include "world.hpp"
#include "utils.hpp"
#include "bvh.hpp"

World::World() : bvh(BVH(this))
{
	objectCounters[ObjectGroup::CAMERAS] = 0;
	objectCounters[ObjectGroup::LIGHTS] = 0;
	objectCounters[ObjectGroup::SHAPES] = 0;
	objectCounters[ObjectGroup::PLANES] = 0;

}

World::~World()
{
	deleteVElements(cameras);
	deleteVElements(lights);
	deleteVElements(shapes);
	deleteVElements(planes);
	deleteVElements(materials);
}


void World::setFlag(Uint16 flag) {
	this->flags |= flag;	// Устанавливаем биты
}

void World::resetFlag(Uint16 flag) {
	this->flags &= ~flag;	// Сбрасываем биты
}

bool World::isFlagSet(Uint16 flag) {
	return (this->flags & flag) != 0;	// Проверяем биты
}

bool World::toggleFlag(Uint16 flag) {
	this->flags ^= flag;	// Переключаем биты
	return (this->flags & flag) != 0;
}
