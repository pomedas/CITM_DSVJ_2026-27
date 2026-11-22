#include "Engine.h"
#include "Input.h"
#include "Audio.h"
#include "Render.h"
#include "Scene.h"
#include "Log.h"
#include "EntityManager.h"
#include "Player.h"
#include "Entity.h"
#include "Item.h"
#include "Map.h"
#include "Enemy.h"
#include "pugixml.hpp"

Scene::Scene() : Module()
{
	name = "scene";
}

// Destructor
Scene::~Scene()
{}

// Called before render is available
bool Scene::Awake()
{
	LOG("Loading Scene");
	bool ret = true;

	// L15: TODO 2: Remove the calls to instantiate the entities: they now come from the map
	// L04: TODO 3a: Instantiate the player through the entity manager
	player = std::dynamic_pointer_cast<Player>(Engine::GetInstance().entityManager->CreateEntity(EntityType::PLAYER));

	// L10: TODO 4: Hand the player its <player> config.xml section
	player->SetParameters(Engine::GetInstance().entityManager->configParameters.child("player"));

	// L08: TODO 4: Create an item through the entity manager
	std::shared_ptr<Item> item = std::dynamic_pointer_cast<Item>(Engine::GetInstance().entityManager->CreateEntity(EntityType::ITEM));
	item->SetParameters(Engine::GetInstance().entityManager->configParameters.child("item"));
	item->position = Vector2D(150, 200);

	return ret;
}

// Called before the first frame
bool Scene::Start()
{
	//Engine::GetInstance().audio->PlayMusic("Assets/Audio/Music/level-iv-339695.wav");

	// L06: TODO 7: Load the map through the map module
	Engine::GetInstance().map->Load("Assets/Maps/", "MapTemplate.tmx");

	// L15: TODO 2: Remove the calls to instantiate the entity and call CreateEntitiesFromMap()
	// L11
	enemy = std::dynamic_pointer_cast<Enemy>(Engine::GetInstance().entityManager->CreateEntity(EntityType::ENEMY));
	enemy->SetParameters(Engine::GetInstance().entityManager->configParameters.child("enemy"));
	enemy->position = Vector2D(700, 500);

	return true;
}

// Called each loop iteration
bool Scene::PreUpdate()
{
	return true;
}

// Called each loop iteration
bool Scene::Update(float dt)
{
	// L03: TODO 3: Make the camera movement independent of framerate.
	//   - Declare a camSpeed of 200.0f (pixels per second).
	//   - Multiply camSpeed by dt before adding/subtracting it below.
	//   - camera.x / camera.y are float (SDL_FRect), so just assign the result.
	float camSpeed = 200.0f;

	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_UP) == KEY_REPEAT)
		Engine::GetInstance().render->camera.y -= camSpeed * dt;

	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_DOWN) == KEY_REPEAT)
		Engine::GetInstance().render->camera.y += camSpeed * dt;

	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_LEFT) == KEY_REPEAT)
		Engine::GetInstance().render->camera.x -= camSpeed * dt;

	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_RIGHT) == KEY_REPEAT)
		Engine::GetInstance().render->camera.x += camSpeed * dt;

	return true;
}

// Called each loop iteration
bool Scene::PostUpdate()
{
	bool ret = true;

	// L15: TODO 3: F5 saves the game

	// L15: TODO 4: F6 loads the game

	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_ESCAPE) == KEY_DOWN)
		ret = false;

	return ret;
}

// Called before quitting
bool Scene::CleanUp()
{
	LOG("Freeing scene");

	return true;
}

// L11 Return the player position
Vector2D Scene::GetPlayerPosition()
{
	std::shared_ptr<Entity> entity = Engine::GetInstance().entityManager->GetEntity(EntityType::PLAYER);
	std::shared_ptr<Player> player = std::dynamic_pointer_cast<Player>(entity);
	if (player == nullptr) return Vector2D(0, 0);
	return player->GetPosition();
}

// L15: TODO 2: Create an entity of the class
std::shared_ptr<Entity> Scene::CreateEntity(const std::string& className, float x, float y) {

	return nullptr;
}

// L15: TODO 2: Create every entity listed in the map's "Entities" object layer.
void Scene::CreateEntitiesFromMap()
{

}

// L15: TODO 3: Write the state of the game to savegame.xml
void Scene::SaveState()
{

}

// L15: TODO 4: Load the entities from savegame.xml
void Scene::LoadState()
{

}
