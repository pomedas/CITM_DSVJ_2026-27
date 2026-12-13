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
	std::shared_ptr<UIElement> uiElement = std::make_shared<UIElement>();

	// L16: TODO 2: Implement CreateUIElement function that instantiates a new UIElement according to the UIElementType and add it to the list of UIElements
	//Call the constructor according to the UIElementType
	switch (type)
	{
	case UIElementType::BUTTON:
		uiElement = std::make_shared<UIButton>(id, bounds, text);
		break;
	}

	//Set the observer
	uiElement->observer = observer;

	//Set the size of its text
	uiElement->fontSize = fontSize;

	// Created GuiControls are add it to the list of controls
	UIElementsList.push_back(uiElement);

	return uiElement;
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

	// L17: Remove them too, or they would keep drawing over the next scene
	UIElementsList.clear();

	return true;
}
