#include "world.hpp"
#include "utils.hpp"

World::World()
{}

World::~World()
{
	deleteVElements(cameras);
	deleteVElements(lights);
	deleteVElements(shapes);
	deleteVElements(planes);
	deleteMElements(materials);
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
