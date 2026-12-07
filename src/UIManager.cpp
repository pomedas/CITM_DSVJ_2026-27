#include "UIManager.h"
#include "UIButton.h"
#include "Engine.h"
#include "Input.h"
#include "Textures.h"
#include "Audio.h"

UIManager::UIManager() :Module()
{
	name = "UIManager";
}

UIManager::~UIManager() {}

bool UIManager::Start()
{
	return true;
}

std::shared_ptr<UIElement> UIManager::CreateUIElement(UIElementType type, int id, const char* text, SDL_Rect bounds, Module* observer, float fontSize, SDL_Rect sliderBounds)
{
	// L16: TODO 2: Implement CreateUIElement function that instantiates a new UIElement according to the UIElementType and add it to the list of UIElements
	//   - Call the constructor according to the UIElementType (only BUTTON today)
	//   - Set its observer and its fontSize
	//   - Add it to UIElementsList and return it

	return nullptr;
}

bool UIManager::Update(float dt)
{	
	for (const auto& control : UIElementsList)
	{
		control->Update(dt);
	}

	return true;
}

bool UIManager::PostUpdate()
{
	// Rendering only, once every element's Update() for this frame has run
	for (const auto& control : UIElementsList)
	{
		control->Draw();
	}

	return true;
}

// L16: Is the mouse on top of any UI element?
bool UIManager::IsMouseOverUI() const
{
	int mouseX, mouseY;
	Engine::GetInstance().input.get()->GetMousePosition(mouseX, mouseY);

	for (const auto& element : UIElementsList)
	{
		SDL_Rect b = element->bounds;
		if (mouseX > b.x && mouseX < b.x + b.w && mouseY > b.y && mouseY < b.y + b.h)
		{
			return true;
		}
	}

	return false;
}

bool UIManager::CleanUp()
{
	for (const auto& uiElement : UIElementsList)
	{
		uiElement->CleanUp();
	}

	return true;
}
