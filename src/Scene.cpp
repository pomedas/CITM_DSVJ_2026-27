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
#include "UIManager.h"
#include "UIButton.h"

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

	// L15: TODO 2: Remove calls to instantiate entity

	return ret;
}

// Called before the first frame
bool Scene::Start()
{
	// L17: TODO 2: Everything below belongs to a scene. Move it to LoadMainMenu() and
	// LoadLevel1(), and load the first scene here with LoadScene()

	// play music in loop
	Engine::GetInstance().audio->PlayMusic("Assets/Audio/Music/level-iv-339695.wav", 2.0f, true);

	// L06: TODO 7: Load the map through the map module
	Engine::GetInstance().map->Load("Assets/Maps/", "MapTemplate.tmx");

	// L15: TODO 2: Remove calls to instantiate entity and call CreateEntitiesFromMap()
	CreateEntitiesFromMap();

	// L16: TODO 1: Create a button through the UIManager, with this scene as its observer
	//Engine::GetInstance().uiManager.get()->CreateUIElement(
	//	UIElementType::BUTTON, 1, "My Button", { 100, 100, 120, 40 }, this,15);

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

	// L17: TODO 2: add a condition to execute code according to the currentScene variable
	// ..

	// L17: TODO 4 / TODO 5: The camera keys above belong to the levels.
	// Move them to UpdateLevel1() and UpdateLevel2()

	return true;
}

// Called each loop iteration
bool Scene::PostUpdate()
{
	bool ret = true;

	// L17: TODO 2: add a condition to execute code according to the currentScene variable
	// ..

	// L17: TODO 4 / TODO 5: The two keys below belong to the levels.
	// Move them to PostUpdateLevel1() and PostUpdateLevel2(), with the keys that change scene

	// L15: TODO 3: F5 saves the game
	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_F5) == KEY_DOWN)
		SaveState();

	// L15: TODO 4: F6 loads the game
	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_F6) == KEY_DOWN)
		LoadState();

	// L17: TODO 3: Deferred: a UI event arrives while the UI list is being iterated, so we change scene here.
	// If a change was requested, apply it with ChangeScene()
	// ..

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

	// The class name written in the map / save file decides the entity type
	EntityType type = EntityType::UNKNOWN;
	// The name of the node in config.xml that contains the parameters for this entity type
	std::string configXMLNodeName = "";

	if (className == "Player")
	{
		type = EntityType::PLAYER;
		configXMLNodeName = "player";
	}
	else if (className == "Item")
	{
		type = EntityType::ITEM;
		configXMLNodeName = "item";
	}
	else if (className == "Enemy")
	{
		type = EntityType::ENEMY;
		configXMLNodeName = "enemy";
	}

	if (type != EntityType::UNKNOWN)
	{
		std::shared_ptr<Entity> entity = Engine::GetInstance().entityManager->CreateEntity(type);
		entity->SetParameters(Engine::GetInstance().entityManager->configParameters.child(configXMLNodeName.c_str()));
		entity->position = Vector2D(x, y);
		return entity;
	}
	else {
		LOG("Scene: unknown entity class %s", className.c_str());
		return nullptr;
	}
}

// L15: TODO 2: Create every entity listed in the map's "Entities" object layer.
void Scene::CreateEntitiesFromMap()
{
	const ObjectGroup* group = Engine::GetInstance().map->GetObjectGroup("Entities");
	if (group == nullptr) return;

	for (const auto& object : group->objects)
	{
		CreateEntity(object.className, object.x, object.y);
	}
}

// L15: TODO 3: Write the state of the game to savegame.xml
void Scene::SaveState()
{
	// Create a new XML document to save the game state
	pugi::xml_document saveFile;

	// Create the root node for the savegame
	pugi::xml_node root = saveFile.append_child("savegame");

	// In the future we can have multiple maps, so we save the name of the map as attribute of the scene node.
	root.append_child("scene").append_attribute("map") = Engine::GetInstance().map->mapFileName.c_str();

	// append the entities node, which will contain all the entities in the game
	pugi::xml_node entitiesNode = root.append_child("entities");

	// We go through the list of entities and save the active ones.
	for (const auto& entity : Engine::GetInstance().entityManager->entities)
	{
		if (!entity->active) continue;

		// The class name is what the map uses too, so the file is human readable
		const char* className = nullptr;
		switch (entity->type)
		{
		case EntityType::PLAYER:
			className = "Player";
			break;
		case EntityType::ITEM:
			className = "Item";
			break;
		case EntityType::ENEMY:
			className = "Enemy";
			break;
		default: break;
		}

		if (className == nullptr) continue;

		pugi::xml_node entityNode = entitiesNode.append_child("entity");
		entityNode.append_attribute("class") = className;
		entityNode.append_attribute("x") = entity->position.getX();
		entityNode.append_attribute("y") = entity->position.getY();
	}

	if (saveFile.save_file("savegame.xml")) {
		LOG("Game saved to savegame.xml");
	}
	else {
		LOG("Could not write savegame.xml");
	}
}

// L15: TODO 4: Load the entities from savegame.xml
void Scene::LoadState()
{
	pugi::xml_document saveFile;
	pugi::xml_parse_result result = saveFile.load_file("savegame.xml");

	if (!result)
	{
		LOG("No saved game to load (savegame.xml: %s)", result.description());
		return;
	}

	pugi::xml_node root = saveFile.child("savegame");

	// L17: Next steps: If the game was saved in another level, change to that scene first.
	// The map name is in <scene map="...">
	// ..

	// Destroy all entities in the world, then build it again from the file
	Engine::GetInstance().entityManager->DestroyAll();

	for (pugi::xml_node entityNode = root.child("entities").child("entity"); entityNode; entityNode = entityNode.next_sibling("entity"))
	{
		CreateEntity(entityNode.attribute("class").as_string(), entityNode.attribute("x").as_float(), entityNode.attribute("y").as_float());
	}
}

// L16: TODO 5: Handle the UI events of this scene
bool Scene::OnUIMouseClickEvent(UIElement* uiElement)
{
	// L17: TODO 2: add a condition to execute code according to the currentScene variable

	LOG("UI element %d clicked", uiElement->id);

	// L17: TODO 3: Forward the event to the current scene
	// ..

	return true;
}

// *********************************************
// Scene change functions
// *********************************************

// L17: TODO 2: Define functions to handle scene changes

// *********************************************
// MAIN MENU functions
// *********************************************

// L17: TODO 3: Define specific function for main menu scene: Load, Unload, Handle UI events

// *********************************************
// Level 1 functions
// *********************************************

// L17: TODO 4: Define specific functions for level1 scene: Load, Unload, Update, PostUpdate

// *********************************************
// Level 2 functions
// *********************************************

// L17: TODO 5: Define specific functions for level2 scene: Load, Unload, Update
