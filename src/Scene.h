#pragma once

#include "Module.h"
#include <memory>

class Entity;
class UIButton;

// L17: TODO 1: Create an enum to handle scene identifiers.
enum class SceneID
{
	// ..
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

private:

	// L17: TODO 3: Define specific function for main menu scene: Load, Unload, Handle UI events

	// L17: TODO 4: Define specific functions for level1 scene: Load, Unload, Update, PostUpdate

	// L17: TODO 5: Define specific functions for level2 scene: Load, Unload, Update

	// L15: Create an entity of this class (as written in the map / save file) at (x, y)
	std::shared_ptr<Entity> CreateEntity(const std::string& className, float x, float y);

	// L15: TODO 2: Create every entity listed in the map's "Entities" object layer
	void CreateEntitiesFromMap();

	// L15: TODO 3: Write the state of the game to savegame.xml
	void SaveState();

	// L15: TODO 4: Rebuild the game from savegame.xml
	void LoadState();

	// L17: TODO 1: Declare the scene that is running now (currentScene), starting at the main menu
	// ..

};
