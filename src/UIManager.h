#pragma once

#include "Module.h"
#include "UIElement.h"

#include <list>

class UIManager : public Module
{
public:

	// Constructor
	UIManager();

	// Destructor
	virtual ~UIManager();

	// Called before the first frame
	 bool Start();

	 // Called each loop iteration
	 bool Update(float dt);

	 // Called each loop iteration, after all Updates
	 bool PostUpdate();

	// Called before quitting
	bool CleanUp();

	// L16: Is the mouse on top of any UI element?
	bool IsMouseOverUI() const;

	// Additional methods
	std::shared_ptr<UIElement> CreateUIElement(UIElementType type, int id, const char* text, SDL_Rect bounds, Module* observer, float fontSize = 25.0f, SDL_Rect sliderBounds = { 0,0,0,0 });

public:

	std::list<std::shared_ptr<UIElement>> UIElementsList;
	SDL_Texture* texture;

};
