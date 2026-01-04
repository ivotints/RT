#include "flags.hpp"

Flags::Flags() : flags(0)
{}

Flags::Flags(flags_t flags_) : flags(flags_)
{}

Flags::~Flags()
{}

void Flags::setFlag(flags_t flag) {
	this->flags |= flag;	// Устанавливаем биты
}

void Flags::resetFlag(flags_t flag) {
	this->flags &= ~flag;	// Сбрасываем биты
}

bool Flags::isFlagSet(flags_t flag) {
	return (this->flags & flag) != 0;	// Проверяем биты
}

bool Flags::toggleFlag(flags_t flag) {
	this->flags ^= flag;	// Переключаем биты
	return (this->flags & flag) != 0;
}