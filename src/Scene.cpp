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
	LoadScene(SceneID::MAIN_MENU);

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
	// L17: TODO 2: add a condition to execute code according to the currentScene variable

	if(currentScene == SceneID::MAIN_MENU)
	{

	}
	else if (currentScene == SceneID::LEVEL1) 
	{
		UpdateLevel1(dt);
	}
	else if (currentScene == SceneID::LEVEL2)
	{
		UpdateLevel2(dt);
	}

	return true;
}

// Called each loop iteration
bool Scene::PostUpdate()
{
	bool ret = true;

	// L17: TODO 2: add a condition to execute code according to the currentScene variable
	if (currentScene == SceneID::MAIN_MENU)
	{
		// Call post update for the main menu scene
	}
	else if (currentScene == SceneID::LEVEL1) 
	{
		// Call post update for the level 1 scene
		PostUpdateLevel1();
	}
	else if (currentScene == SceneID::LEVEL2)
	{
		// Call post update for the level 2 scene
		PostUpdateLevel2();
	}

	// L17: TODO 3: Deferred: a UI event arrives while the UI list is being iterated, so we change scene here.
	// If a change was requested, apply it with ChangeScene() and return
	if (sceneChangeRequested) {
		sceneChangeRequested = false;
		ChangeScene(pendingScene);
	}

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
	if(currentScene == SceneID::MAIN_MENU)
	{
		HandleMainMenuUIEvents(uiElement);
	}
	else if(currentScene == SceneID::LEVEL1)
	{
		// Handle level 1 UI events
	}
	else if(currentScene == SceneID::LEVEL2)
	{
		// Handle level 2 UI events
	}

	return true;
}

// *********************************************
// Scene change functions
// *********************************************

// L17: TODO 2: Define functions to handle scene chnages. 

void Scene::LoadScene(SceneID newScene) {

	if(newScene == SceneID::MAIN_MENU)
	{
		LoadMainMenu();
	}
	else if(newScene == SceneID::LEVEL1)
	{
		LoadLevel1();
	}
	else if(newScene == SceneID::LEVEL2)
	{
		LoadLevel2();
	}

	currentScene = newScene;
}

void Scene::ChangeScene(SceneID newScene) {
	UnloadCurrentScene();
	currentScene = newScene;
	LoadScene(currentScene);
}

void Scene::UnloadCurrentScene() {

	if(currentScene == SceneID::MAIN_MENU)
	{
		UnloadMainMenu();
	}
	else if(currentScene == SceneID::LEVEL1)
	{
		UnloadLevel1();
	}
	else if(currentScene == SceneID::LEVEL2)
	{
		UnloadLevel2();
	}

}

// *********************************************
// MAIN MENU functions
// *********************************************

// L17: TODO 3: Define specific function for main menu scene: Load, Unload, Handle UI events
void Scene::LoadMainMenu() {
	// play music in loop
	Engine::GetInstance().audio->PlayMusic("Assets/Audio/Music/retro-gaming-short-248416.wav");

	std::dynamic_pointer_cast<UIButton>(
		Engine::GetInstance().uiManager->CreateUIElement(
			UIElementType::BUTTON, 1, "Play", { 580, 340, 120, 40 }, this));
}
void Scene::UnloadMainMenu() {
	Engine::GetInstance().uiManager->CleanUp();
}

void Scene::HandleMainMenuUIEvents(UIElement* uiElement) {
	// The Play button
	if (uiElement->id == 1)
	{
		pendingScene = SceneID::LEVEL1;
		sceneChangeRequested = true;
	}
}

// *********************************************
// Level 1 functions
// *********************************************

// L17: TODO 4: Define specific functions for level1 scene: Load, Unload, Update, PostUpdate
void Scene::LoadLevel1() {
	// play music in loop
	Engine::GetInstance().audio->PlayMusic("Assets/Audio/Music/level-iv-339695.wav", 2.0f, true);

	// L06: TODO 7: Load the map through the map module
	Engine::GetInstance().map->Load("Assets/Maps/", "MapTemplate.tmx");

	// L15: TODO 2: Remove calls to instantiate entity and call CreateEntitiesFromMap()
	CreateEntitiesFromMap();
}

void Scene::UnloadLevel1() {
	Engine::GetInstance().uiManager->CleanUp();
	Engine::GetInstance().entityManager->DestroyAll();
	Engine::GetInstance().map->CleanUp();
}

void Scene::UpdateLevel1(float dt) {

	// L03: TODO 3: Make the camera movement independent of framerate.
	//   - Declare a camSpeed of 200.0f (pixels per second).
	//   - Multiply camSpeed by dt before adding/subtracting it below.
	//   - camera.x / camera.y are float (SDL_FRect), so just assign the result.

	float camSpeed = 200.0f;

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_UP) == KEY_REPEAT)
		Engine::GetInstance().render->camera.y -= camSpeed * dt;

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_DOWN) == KEY_REPEAT)
		Engine::GetInstance().render->camera.y += camSpeed * dt;

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_LEFT) == KEY_REPEAT)
		Engine::GetInstance().render->camera.x -= camSpeed * dt;

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_RIGHT) == KEY_REPEAT)
		Engine::GetInstance().render->camera.x += camSpeed * dt;

	// L18: deliberate leak for the demo
	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_L) == KEY_DOWN)
	{
		char* leak = new char[1024 * 1024];   // 1 MB, never deleted
		leak[0] = 0;
	}
}

void Scene::PostUpdateLevel1() {

	// L15: TODO 3: F5 saves the game
	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_F5) == KEY_DOWN)
		SaveState();

	// L15: TODO 4: F6 loads the game
	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_F6) == KEY_DOWN)
		LoadState();

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_0) == KEY_DOWN)
	{
		pendingScene = SceneID::MAIN_MENU;
		sceneChangeRequested = true;
	}
	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_2) == KEY_DOWN)
	{
		pendingScene = SceneID::LEVEL2;
		sceneChangeRequested = true;
	}
}

// *********************************************
// Level 2 functions
// *********************************************

// L17: TODO 5: Define specific functions for level2 scene: Load, Unload, Update

void Scene::LoadLevel2() {
	Engine::GetInstance().audio->PlayMusic("Assets/Audio/Music/that-8-bit-music-322062.wav", 2.0f, true);
	Engine::GetInstance().map->Load("Assets/Maps/", "MapTemplateLevel2.tmx");
	CreateEntitiesFromMap();
}

void Scene::UnloadLevel2() {
	Engine::GetInstance().uiManager->CleanUp();
	Engine::GetInstance().entityManager->DestroyAll();
	Engine::GetInstance().map->CleanUp();
}

void Scene::UpdateLevel2(float dt) {

	float camSpeed = 200.0f;

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_UP) == KEY_REPEAT)
		Engine::GetInstance().render->camera.y -= camSpeed * dt;

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_DOWN) == KEY_REPEAT)
		Engine::GetInstance().render->camera.y += camSpeed * dt;

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_LEFT) == KEY_REPEAT)
		Engine::GetInstance().render->camera.x -= camSpeed * dt;

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_RIGHT) == KEY_REPEAT)
		Engine::GetInstance().render->camera.x += camSpeed * dt;
}

void Scene::PostUpdateLevel2() {

	// L15: TODO 3: F5 saves the game
	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_F5) == KEY_DOWN)
		SaveState();

	// L15: TODO 4: F6 loads the game
	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_F6) == KEY_DOWN)
		LoadState();

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_0) == KEY_DOWN)
	{
		pendingScene = SceneID::MAIN_MENU;
		sceneChangeRequested = true;
	}

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_1) == KEY_DOWN)
	{
		pendingScene = SceneID::LEVEL1;
		sceneChangeRequested = true;
	}
}
