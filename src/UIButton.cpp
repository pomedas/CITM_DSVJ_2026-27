#include "UIButton.h"
#include "Render.h"
#include "Engine.h"
#include "Audio.h"

UIButton::UIButton(int id, SDL_Rect bounds, const char* text) : UIElement(UIElementType::BUTTON, id)
{
	this->bounds = bounds;
	this->text = text;

	canClick = true;
	drawBasic = false;
}

UIButton::~UIButton()
{

}

bool UIButton::Update(float dt)
{
	if (state != UIElementState::DISABLED)
	{
		// L16: TODO 3: Update the state of the button according to the mouse position
		// The mouse and the UI are both in screen space, so the camera plays no part here
		int mouseX, mouseY;
		Engine::GetInstance().input.get()->GetMousePosition(mouseX, mouseY);

		//If the position of the mouse is inside the bounds of the button
		if (mouseX > bounds.x && mouseX < bounds.x + bounds.w && mouseY > bounds.y && mouseY < bounds.y + bounds.h) {

			state = UIElementState::FOCUSED;

			if (Engine::GetInstance().input.get()->GetMouseButtonDown(SDL_BUTTON_LEFT) == KEY_REPEAT) {
				state = UIElementState::PRESSED;
			}

			// L16: TODO 5: Detect button click on the UIButton and notify the observer
			if (Engine::GetInstance().input.get()->GetMouseButtonDown(SDL_BUTTON_LEFT) == KEY_UP) {
				NotifyObserver();
			}
		}
		else {
			state = UIElementState::NORMAL;
		}
	}

	return true;
}

bool UIButton::Draw()
{
	// L16: TODO 4: Draw the button according to its state
	switch (state)
	{
	case UIElementState::DISABLED:
		Engine::GetInstance().render.get()->DrawRectangle(bounds, 200, 200, 200, 255, true, false);
		break;
	case UIElementState::NORMAL:
		Engine::GetInstance().render.get()->DrawRectangle(bounds, 0, 0, 255, 255, true, false);
		break;
	case UIElementState::FOCUSED:
		Engine::GetInstance().render.get()->DrawRectangle(bounds, 0, 0, 20, 255, true, false);
		break;
	case UIElementState::PRESSED:
		Engine::GetInstance().render.get()->DrawRectangle(bounds, 0, 255, 0, 255, true, false);
		break;
	}

	// L16: TODO 6: Draw the label of the button with render->DrawText()
	// A button without a label has nothing to write
	if (!text.empty())
	{
		// Draw the label at its natural size, centred in the button
		int textW, textH;
		Engine::GetInstance().render.get()->GetTextSize(text.c_str(), textW, textH, fontSize);
		int textX = bounds.x + (bounds.w - textW) / 2;
		int textY = bounds.y + (bounds.h - textH) / 2;

		Engine::GetInstance().render.get()->DrawText(text.c_str(), textX, textY, 0, 0, { 255,255,255,255 }, fontSize);
	}

	return true;
}
