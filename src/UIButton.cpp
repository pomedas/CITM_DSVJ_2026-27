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
	// L16: TODO 3: Update the state of the button according to the mouse position
	//   - A DISABLED button does not react
	//   - Mouse inside the bounds: FOCUSED, or PRESSED while the left button is held
	//   - Mouse outside: NORMAL

	// L16: TODO 5: Detect button click on the UIButton and notify the observer

	return true;
}

bool UIButton::Draw()
{
	// L16: TODO 4: Draw the button according to its state
	//   - A filled rectangle per state with render->DrawRectangle(), without the camera

	// L16: TODO 6: Draw the label of the button with render->DrawText()
	//   - Centre it in the button: render->GetTextSize() tells you how big the text will be
	//   - A button without a label has nothing to write

	return true;
}
