#include "world.hpp"
#include "utils.hpp"
#include "bvh.hpp"

void createDefaultMaterials(World* world);

World::World() : bvh(BVH(this))
{
	objectCounters[ObjectGroup::CAMERAS] = 0;
	objectCounters[ObjectGroup::LIGHTS] = 0;
	objectCounters[ObjectGroup::SHAPES] = 0;
	objectCounters[ObjectGroup::PLANES] = 0;
	createDefaultMaterials(this);
}

void createDefaultMaterials(World* world)
{
	// 1. Дефолтный (Серый матовый) - на случай ошибок
	Material* def = new Material();
	def->materialType = DIFFUSE;
	def->albedo = {0.8f, 0.8f, 0.8f, 1.f};
	world->materials.push_back(def);
	world->materialName2Idx["default"] = world->materials.size() - 1;

	// 2. Матовые цветные (идеально для стен Cornell Box)
	Material* whiteWall = new Material();
	whiteWall->materialType = DIFFUSE;
	whiteWall->albedo = {0.8f, 0.8f, 0.8f, 1.f}; // Ярко-красный
	world->materials.push_back(whiteWall);
	world->materialName2Idx["white_wall"] = world->materials.size() - 1;

	Material* redWall = new Material();
	redWall->materialType = DIFFUSE;
	redWall->albedo = {0.8f, 0.1f, 0.1f, 1.f}; // Ярко-красный
	world->materials.push_back(redWall);
	world->materialName2Idx["red_wall"] = world->materials.size() - 1;

	Material* greenWall = new Material();
	greenWall->materialType = DIFFUSE;
	greenWall->albedo = {0.1f, 0.8f, 0.1f, 1.f}; // Ярко-зеленый
	world->materials.push_back(greenWall);
	world->materialName2Idx["green_wall"] = world->materials.size() - 1;

	Material* blueWall = new Material();
	blueWall->materialType = DIFFUSE;
	blueWall->albedo = {0.1f, 0.1f, 0.8f, 1.f}; // Ярко-зеленый
	world->materials.push_back(blueWall);
	world->materialName2Idx["blue_wall"] = world->materials.size() - 1;

	// 3. Идеальное зеркало
	Material* mirror = new Material();
	mirror->materialType = MIRROR;
	mirror->albedo = {1.0f, 1.0f, 1.0f, 1.f}; // Зеркало не поглощает свет
	mirror->metalness = 1.0f;
	mirror->roughness = 0.0f;
	world->materials.push_back(mirror);
	world->materialName2Idx["mirror"] = world->materials.size() - 1;

	// 4. Матовый металл (Золото)
	Material* gold = new Material();
	gold->materialType = METAL;
	gold->albedo = {1.0f, 0.78f, 0.34f, 1.f}; // Физически корректный цвет золота
	gold->metalness = 1.0f;
	gold->roughness = 0.2f; // Легкая шероховатость для красивых бликов
	world->materials.push_back(gold);
	world->materialName2Idx["gold"] = world->materials.size() - 1;

	Material* gold2 = new Material();
	gold2->materialType = METAL;
	gold2->albedo = glsl::vec4(1.00f, 0.766f, 0.336f, 1.0f); 
	gold->metalness = 1.0f;
	gold2->roughness = 0.02f;
	world->materials.push_back(gold2);
	world->materialName2Idx["gold2"] = world->materials.size() - 1;

	// Ещё один металл (Алюминий)
	Material* aluminum = new Material();
	aluminum->materialType = METAL;
	aluminum->albedo = {0.91f, 0.92f, 0.92f, 1.f};
	aluminum->metalness = 1.0f;
	aluminum->roughness = 0.4f; // Более матовый
	world->materials.push_back(aluminum);
	world->materialName2Idx["aluminum"] = world->materials.size() - 1;

	// 5. Стекло
	Material* glass = new Material();
	glass->materialType = GLASS;
	glass->albedo = {1.0f, 1.0f, 1.0f, 1.f}; // Прозрачное стекло
	glass->indexOfRefraction = 1.5f;         // Стандартный IOR оконного стекла
	glass->opacity = 0.0f;                   // Опционально, если будете использовать alpha-канал
	world->materials.push_back(glass);
	world->materialName2Idx["glass"] = world->materials.size() - 1;

	Material* red_glass = new Material();
	red_glass->materialType = GLASS;
	red_glass->albedo = {1.0f, 0.0f, 0.0f, 1.f}; // Прозрачное стекло
	red_glass->indexOfRefraction = 1.5f;         // Стандартный IOR оконного стекла
	red_glass->opacity = 0.0f;                   // Опционально, если будете использовать alpha-канал
	world->materials.push_back(red_glass);
	world->materialName2Idx["red_glass"] = world->materials.size() - 1;

	Material* blue_glass = new Material();
	blue_glass->materialType = GLASS;
	blue_glass->albedo = {0.0f, 0.0f, 1.0f, 1.f}; // Прозрачное стекло
	blue_glass->indexOfRefraction = 1.5f;         // Стандартный IOR оконного стекла
	blue_glass->opacity = 0.0f;                   // Опционально, если будете использовать alpha-канал
	world->materials.push_back(blue_glass);
	world->materialName2Idx["blue_glass"] = world->materials.size() - 1;

	Material* green_glass = new Material();
	green_glass->materialType = GLASS;
	green_glass->albedo = {0.0f, 1.0f, 0.0f, 1.f}; // Прозрачное стекло
	green_glass->indexOfRefraction = 1.5f;         // Стандартный IOR оконного стекла
	green_glass->opacity = 0.0f;                   // Опционально, если будете использовать alpha-канал
	world->materials.push_back(green_glass);
	world->materialName2Idx["green_glass"] = world->materials.size() - 1;

	Material* light_blue_glass = new Material();
	light_blue_glass->materialType = GLASS;
	light_blue_glass->albedo = {0.75f, 0.75f, 1.0f, 1.f}; // Прозрачное стекло
	light_blue_glass->indexOfRefraction = 1.5f;         // Стандартный IOR оконного стекла
	light_blue_glass->opacity = 0.0f;                   // Опционально, если будете использовать alpha-канал
	world->materials.push_back(light_blue_glass);
	world->materialName2Idx["light_blue_glass"] = world->materials.size() - 1;

	// Вода (почти как стекло, но с другим коэффициентом преломления)
	Material* water = new Material();
	water->materialType = GLASS;
	water->albedo = {1.0f, 1.0f, 1.0f, 1.f};
	water->indexOfRefraction = 1.33f;        // Стандартный IOR воды
	world->materials.push_back(water);
	world->materialName2Idx["water"] = world->materials.size() - 1;

	// 6. Источник света (Светящийся материал)
	Material* light = new Material();
	light->materialType = EMISSIVE;
	light->albedo = {1.0f, 1.0f, 1.0f, 1.f}; // Сам по себе белый
	light->visibleEmission = {1.0f, 1.0f, 1.0f, 1.f};  // Виден камере как белый
	light->lightingEmission = {1.0f, 1.0f, 1.0f, 1.f}; // Излучает белый свет
	light->emissionIntensity = 10.0f;        // Сила света
	world->materials.push_back(light);
	world->materialName2Idx["white_light"] = world->materials.size() - 1;

	Material* marlbe = new Material();
	marlbe->materialType = DIFFUSE;
	marlbe->albedo = {1.0f, 1.0f, 1.0f, 1.f}; // Сам по себе белый
	marlbe->albedoMap = new Texture("./textures/marble1.bmp");
	world->materials.push_back(marlbe);
	world->materialName2Idx["marble1"] = world->materials.size() - 1;

	Material* rlt = new Material();
	rlt->materialType = DIFFUSE;
	rlt->albedo = {1.0f, 1.0f, 1.0f, 1.f}; // Сам по себе белый
	rlt->albedoMap = new Texture("./textures/rlt.png");
	world->materials.push_back(rlt);
	world->materialName2Idx["rlt"] = world->materials.size() - 1;

	Material* ksorokol = new Material();
	ksorokol->materialType = DIFFUSE;
	ksorokol->albedo = {1.0f, 1.0f, 1.0f, 1.f}; // Сам по себе белый
	ksorokol->albedoMap = new Texture("./textures/ksorokol.png");
	world->materials.push_back(ksorokol);
	world->materialName2Idx["ksorokol"] = world->materials.size() - 1;

	Material* planTexture = new Material();
	planTexture->materialType = DIFFUSE;
	planTexture->albedo = {1.0f, 1.0f, 1.0f, 1.f}; // Сам по себе белый
	planTexture->albedoMap = new Texture("./textures/XYPlane.jpeg");
	world->materials.push_back(planTexture);
	world->materialName2Idx["plantexture"] = world->materials.size() - 1;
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
