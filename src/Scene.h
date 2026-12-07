#pragma once

#include "Module.h"
#include <memory>

class Entity;
class UIButton;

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

private:
	// L15: Create an entity of this class (as written in the map / save file) at (x, y)
	std::shared_ptr<Entity> CreateEntity(const std::string& className, float x, float y);

	// L15: TODO 2: Create every entity listed in the map's "Entities" object layer
	void CreateEntitiesFromMap();

	// L15: TODO 3: Write the state of the game to savegame.xml
	void SaveState();

	// L15: TODO 4: Rebuild the game from savegame.xml
	void LoadState();

	// L16: TODO 1: declare a button, created through the UIManager
	std::shared_ptr<UIButton> startButton;
};
