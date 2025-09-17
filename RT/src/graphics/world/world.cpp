#include "world.hpp"

World::World()
{}

World::~World()
{}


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
