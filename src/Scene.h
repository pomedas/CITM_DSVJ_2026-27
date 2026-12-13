#pragma once

#include "Module.h"
#include <memory>

class Entity;
class UIButton;

// L17: TODO 1: Create an enum to handle scene identifiers.
enum class SceneID
{
	MAIN_MENU,
	LEVEL1,
	LEVEL2
};

class Scene : public Module
{
public:

	Scene();

	// Destructor
	virtual ~Scene();

	// Called before render is available
	bool Awake();

	// Called before the first frame
	bool Start();

	// Called before all Updates
	bool PreUpdate();

	// Called each loop iteration
	bool Update(float dt);

	// Called before all Updates
	bool PostUpdate();

	// Called before quitting
	bool CleanUp();

	// L11 Return the player position
	Vector2D GetPlayerPosition();

	// L16: TODO 5: handle the UI events of this scene
	bool OnUIMouseClickEvent(UIElement* uiElement);

	// L17: TODO 2: Define functions to handle scene changes
	void LoadScene(SceneID newScene);
	void ChangeScene(SceneID newScene);
	void UnloadCurrentScene();

private:

	// L17: TODO 3: Define specific function for main menu scene: Load, Unload, Handle UI events
	void LoadMainMenu();
	void UnloadMainMenu();
	void HandleMainMenuUIEvents(UIElement* uiElement);

	// L17: TODO 4: Define specific functions for level1 scene: Load, Unload, Update, PostUpdate
	void LoadLevel1();
	void UnloadLevel1();
	void UpdateLevel1(float dt);
	void PostUpdateLevel1();

	// L17: TODO 5: Define specific functions for level2 scene: Load, Unload, Update
	void LoadLevel2();
	void UnloadLevel2();
	void UpdateLevel2(float dt);
	void PostUpdateLevel2();

	// L15: Create an entity of this class (as written in the map / save file) at (x, y)
	std::shared_ptr<Entity> CreateEntity(const std::string& className, float x, float y);

	// L15: TODO 2: Create every entity listed in the map's "Entities" object layer
	void CreateEntitiesFromMap();

	// L15: TODO 3: Write the state of the game to savegame.xml
	void SaveState();

	// L15: TODO 4: Rebuild the game from savegame.xml
	void LoadState();

	// L17: TODO 1: Declare the scene that is running now (currentScene), starting at the main menu
	SceneID currentScene = SceneID::MAIN_MENU;

	SceneID pendingScene = SceneID::MAIN_MENU;
	bool sceneChangeRequested = false;

};
