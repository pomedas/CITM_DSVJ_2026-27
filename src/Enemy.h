#pragma once

#include "Entity.h"
#include "Animation.h"
#include <box2d/box2d.h>
#include <SDL3/SDL.h>
#include "Pathfinding.h"

struct SDL_Texture;

class Enemy : public Entity
{
public:

	Enemy();
	virtual ~Enemy();
	bool Awake();
	bool Start();
	bool Update(float dt);
	bool Draw();
	bool CleanUp();
	void OnCollision(PhysBody* physA, PhysBody* physB);
	void OnCollisionEnd(PhysBody* physA, PhysBody* physB);
	void SetPosition(Vector2D pos);
	Vector2D GetPosition();
	void PerformPathfinding();

public:

	//Declare enemy parameters
	float speed = 4.0f;
	SDL_Texture* texture = NULL;
	int texW, texH;
	PhysBody* pbody = nullptr;

private:
	b2Vec2 velocity;
	AnimationSet anims;
	std::shared_ptr<Pathfinding> pathfinding;

	// L19: TODO 6: A new path is searched every repathInterval frames
	int repathInterval = 30;
	int framesSinceRepath = 0;
};