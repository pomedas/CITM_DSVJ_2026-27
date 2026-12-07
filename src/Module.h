#pragma once

#include <string>
#include "pugixml.hpp"

class UIElement;

class Module
{
public:

	Module() : active(false)
	{}

	void Init()
	{
		active = true;
	}

	// Called before render is available
	virtual bool Awake()
	{
		return true;
	}

	// Called before the first frame
	virtual bool Start()
	{
		return true;
	}

	// Called each loop iteration
	virtual bool PreUpdate()
	{
		return true;
	}

	// Called each loop iteration
	virtual bool Update(float dt)
	{
		return true;
	}

	// Called each loop iteration
	virtual bool PostUpdate()
	{
		return true;
	}

	// Called before quitting
	virtual bool CleanUp()
	{
		return true;
	}

	// L05: TODO 4: Declare a virtual LoadParameters(pugi::xml_node parameters)
	// function here that stores the node in a pugi::xml_node configParameters
	// member
	virtual bool LoadParameters(pugi::xml_node parameters)
	{
		configParameters = parameters;
		return true;
	}

	// L16: Receive UI events. A module overrides this to handle its controls.
	virtual bool OnUIMouseClickEvent(UIElement* uiElement)
	{
		return true;
	}

public:

	std::string name;
	bool active;
	pugi::xml_node configParameters;

};
