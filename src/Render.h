#pragma once

#include "Module.h"
#include "Vector2D.h"
#include "SDL3/SDL.h"
#include "SDL3_ttf/SDL_ttf.h"

class Render : public Module
{
public:

	Render();

	// Destructor
	virtual ~Render();

	// Called before render is available
	bool Awake();

	// Called before the first frame
	bool Start();

	// Called each loop iteration
	bool PreUpdate();
	bool Update(float dt);
	bool PostUpdate();

	// Called before quitting
	bool CleanUp();

	void SetViewPort(const SDL_Rect& rect);
	void ResetViewPort();

	// Drawing
	bool DrawTexture(SDL_Texture* texture, int x, int y, const SDL_Rect* section = NULL, float speed = 1.0f, double angle = 0, int pivotX = INT_MAX, int pivotY = INT_MAX) const;
	bool DrawRectangle(const SDL_Rect& rect, Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255, bool filled = true, bool useCamera = true) const;
	bool DrawLine(int x1, int y1, int x2, int y2, Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255, bool useCamera = true) const;
	bool DrawCircle(int x1, int y1, int redius, Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255, bool useCamera = true) const;

	// L16: Draw a text in screen space
	bool DrawText(const char* text, int x, int y, int w, int h, SDL_Color color, float size) const;

	// L16: Size of a text, to place it before drawing
	bool GetTextSize(const char* text, int& w, int& h, float size) const;

	// L19: TODO 4: True if a rectangle in world coordinates is inside the camera view
	bool IsOnScreenWorldRect(SDL_Rect rect, int marginH = 0, int marginV = 0) const;

	// Set background color
	void SetBackgroundColor(SDL_Color color);

public:

	SDL_Renderer* renderer;
	SDL_FRect camera;
	SDL_Rect viewport;
	SDL_Color background;

private:
	bool vsync = false;

	// L16: Font used by DrawText()
	TTF_Font* font = nullptr;

	// L16: Change the size of the font, only if it is not the current one
	void SetFontSize(float size) const;
};
