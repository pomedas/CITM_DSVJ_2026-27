#pragma once

#include "UIElement.h"
#include "Vector2D.h"

class UIButton : public UIElement
{

public:

	UIButton(int id, SDL_Rect bounds, const char* text);
	virtual ~UIButton();

	// Called each loop iteration
	bool Update(float dt);

	// Called each loop iteration, after all Updates
	bool Draw();

private:

	bool canClick = true;
	bool drawBasic = false;
};
