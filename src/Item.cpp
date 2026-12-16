#include "Item.h"
#include "Engine.h"
#include "Textures.h"
#include "Render.h"
#include "Log.h"
#include "Physics.h"
#include "tracy/Tracy.hpp"

Item::Item() : Entity(EntityType::ITEM)
{
	name = "item";
}

Item::~Item() {}

bool Item::Awake() {
	return true;
}

bool Item::Start() {
	// L15: The texture path comes from the <item> section of config.xml
	texture = Engine::GetInstance().textures->Load(parameters.child("texture").attribute("path").as_string());
	Engine::GetInstance().textures->GetSize(texture, texW, texH);

	// L08: TODO 4: Add a physics to an item - initialize the physics body
	pbody = Engine::GetInstance().physics->CreateCircle((int)position.getX(), (int)position.getY(), texW / 2, bodyType::DYNAMIC);
	pbody->listener = this; // Set the listener to this item instance, it will useful for accesing the class when a collision happens

	// L08: TODO 7: Assign collider type
	pbody->ctype = ColliderType::ITEM;

	return true;
}

bool Item::Update(float dt)
{
	// L18: TODO 4: Profile the cost of the item update
	ZoneScoped;

	// L08: TODO 4: Add a physics to an item - update the position of the object from the physics.
	int x, y;
	pbody->GetPosition(x, y);
	position.setX((float)x);
	position.setY((float)y);

	return true;
}

bool Item::Draw()
{
	// L08: TODO 4: Add a physics to an item - update the position of the object from the physics.
	Engine::GetInstance().render->DrawTexture(texture, (int)position.getX() - texW / 2, (int)position.getY() - texH / 2);
	return true;
}

bool Item::CleanUp()
{
	// Release the physics body first, then the texture
	if (pbody != nullptr)
	{
		pbody->listener = nullptr;
		Engine::GetInstance().physics->DeletePhysBody(pbody);
		pbody = nullptr;
	}

	if (texture != nullptr)
	{
		Engine::GetInstance().textures->UnLoad(texture);
		texture = nullptr;
	}
	return true;
}

bool Item::Destroy()
{
	LOG("Destroying item");
	pendingToDelete = true;
	return true;
}
