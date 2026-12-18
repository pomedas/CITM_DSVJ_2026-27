#include "Engine.h"
#include "Window.h"
#include "Render.h"
#include "Log.h"

#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Render::Render() : Module()
{
	name = "render";
	background.r = 0;
	background.g = 0;
	background.b = 0;
	background.a = 0;
}

// Destructor
Render::~Render()
{
}

// Called before render is available
bool Render::Awake()
{
	LOG("Create SDL rendering context");
	bool ret = true;

	float scale = Engine::GetInstance().window->GetScale();
	SDL_Window* window = Engine::GetInstance().window->window;

	// L05: TODO 5: Load the vsync setting from config.xml
	pugi::xml_attribute vsyncAttr = configParameters.child("vsync").attribute("value");
	if (vsyncAttr.empty()) {
		LOG("config.xml: missing render/vsync@value, using default false");
		vsync = vsyncAttr.as_bool();
	}

	// SDL3: no flags; create default renderer and set vsync separately
	renderer = SDL_CreateRenderer(window, nullptr);

	if (renderer == NULL)
	{
		LOG("Could not create the renderer! SDL_Error: %s\n", SDL_GetError());
		ret = false;
	}
	else
	{
		if (vsync)
		{
			if (!SDL_SetRenderVSync(renderer, 1))
			{
				LOG("Warning: could not enable vsync: %s", SDL_GetError());
			}
			else
			{
				LOG("Using vsync");
			}
		}

		camera.w = Engine::GetInstance().window->width / scale;
		camera.h = Engine::GetInstance().window->height / scale;
		camera.x = 0;
		camera.y = 0;
	}

	// L16: Load the font path from config.xml
	std::string fontPath;

	pugi::xml_attribute fontPathAttr = configParameters.child("font").attribute("path");
	if (fontPathAttr.empty()) {
		LOG("config.xml: missing render/font@path, using default %s", fontPath.c_str());
	}
	else {
		fontPath = fontPathAttr.as_string();
	}

	// L16: Initialise SDL_ttf and load the font into memory
	if (!TTF_Init()) LOG("Could not initialise SDL_ttf: %s", SDL_GetError());

	// TTF_OpenFont() needs a size, but each text is drawn at the size it asks for
	font = TTF_OpenFont(fontPath.c_str(), 15.0f);
	if (font == nullptr) LOG("Could not load font %s: %s", fontPath.c_str(), SDL_GetError());

	return ret;
}

// Called before the first frame
bool Render::Start()
{
	LOG("render start");
	// back background
	if (!SDL_GetRenderViewport(renderer, &viewport))
	{
		LOG("SDL_GetRenderViewport failed: %s", SDL_GetError());
	}
	return true;
}

// Called each loop iteration
bool Render::PreUpdate()
{
	SDL_RenderClear(renderer);
	return true;
}

bool Render::Update(float dt)
{
	return true;
}

bool Render::PostUpdate()
{
	SDL_SetRenderDrawColor(renderer, background.r, background.g, background.g, background.a);
	SDL_RenderPresent(renderer);
	return true;
}

// Called before quitting
bool Render::CleanUp()
{
	LOG("Destroying SDL render");

	// L16: Release the font and SDL_ttf before the renderer
	if (font != nullptr) { TTF_CloseFont(font); font = nullptr; }
	TTF_Quit();

	SDL_DestroyRenderer(renderer);
	return true;
}

void Render::SetBackgroundColor(SDL_Color color)
{
	background = color;
}

void Render::SetViewPort(const SDL_Rect& rect)
{
	SDL_SetRenderViewport(renderer, &rect);
}

void Render::ResetViewPort()
{
	SDL_SetRenderViewport(renderer, &viewport);
}

// Blit to screen
bool Render::DrawTexture(SDL_Texture* texture, int x, int y, const SDL_Rect* section, float speed, double angle, int pivotX, int pivotY) const
{
	bool ret = true;
	float scale = Engine::GetInstance().window->GetScale();

	// SDL3 uses float rects for rendering
	SDL_FRect rect;
	rect.x = std::round(camera.x * speed + x * scale);
	rect.y = std::round(camera.y * speed + y * scale);

	if (section != NULL)
	{
		rect.w = (float)(section->w * scale);
		rect.h = (float)(section->h * scale);
	}
	else
	{
		float tw = 0.0f, th = 0.0f;
		if (!SDL_GetTextureSize(texture, &tw, &th))
		{
			LOG("SDL_GetTextureSize failed: %s", SDL_GetError());
			return false;
		}
		rect.w = tw * scale;
		rect.h = th * scale;
	}

	const SDL_FRect* src = NULL;
	SDL_FRect srcRect;
	if (section != NULL)
	{
		srcRect.x = (float)section->x;
		srcRect.y = (float)section->y;
		srcRect.w = (float)section->w;
		srcRect.h = (float)section->h;
		src = &srcRect;
	}

	SDL_FPoint* p = NULL;
	SDL_FPoint pivot;
	if (pivotX != INT_MAX && pivotY != INT_MAX)
	{
		pivot.x = (float)pivotX;
		pivot.y = (float)pivotY;
		p = &pivot;
	}

	// SDL3: returns bool; map to int-style check
	int rc = SDL_RenderTextureRotated(renderer, texture, src, &rect, angle, p, SDL_FLIP_NONE) ? 0 : -1;
	if (rc != 0)
	{
		LOG("Cannot blit to screen. SDL_RenderTextureRotated error: %s", SDL_GetError());
		ret = false;
	}

	return ret;
}

bool Render::DrawRectangle(const SDL_Rect& rect, Uint8 r, Uint8 g, Uint8 b, Uint8 a, bool filled, bool use_camera) const
{
	bool ret = true;
	float scale = Engine::GetInstance().window->GetScale();

	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	SDL_SetRenderDrawColor(renderer, r, g, b, a);

	SDL_FRect rec;
	if (use_camera)
	{
		rec.x = std::round(camera.x + rect.x * scale);
		rec.y = std::round(camera.y + rect.y * scale);
		rec.w = rect.w * scale;
		rec.h = rect.h * scale;
	}
	else
	{
		rec.x = std::round(rect.x * scale);
		rec.y = std::round(rect.y * scale);
		rec.w = rect.w * scale;
		rec.h = rect.h * scale;
	}

	int result = (filled ? SDL_RenderFillRect(renderer, &rec) : SDL_RenderRect(renderer, &rec)) ? 0 : -1;

	if (result != 0)
	{
		LOG("Cannot draw quad to screen. SDL_RenderFillRect/SDL_RenderRect error: %s", SDL_GetError());
		ret = false;
	}

	return ret;
}

bool Render::DrawLine(int x1, int y1, int x2, int y2, Uint8 r, Uint8 g, Uint8 b, Uint8 a, bool use_camera) const
{
	bool ret = true;
	float scale = Engine::GetInstance().window->GetScale();

	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	SDL_SetRenderDrawColor(renderer, r, g, b, a);

	float X1, Y1, X2, Y2;

	if (use_camera)
	{
		X1 = std::round(camera.x + x1 * scale);
		Y1 = std::round(camera.y + y1 * scale);
		X2 = std::round(camera.x + x2 * scale);
		Y2 = std::round(camera.y + y2 * scale);
	}
	else
	{
		X1 = std::round(x1 * scale);
		Y1 = std::round(y1 * scale);
		X2 = std::round(x2 * scale);
		Y2 = std::round(y2 * scale);
	}

	int result = SDL_RenderLine(renderer, X1, Y1, X2, Y2) ? 0 : -1;

	if (result != 0)
	{
		LOG("Cannot draw quad to screen. SDL_RenderLine error: %s", SDL_GetError());
		ret = false;
	}

	return ret;
}

bool Render::DrawCircle(int x, int y, int radius, Uint8 r, Uint8 g, Uint8 b, Uint8 a, bool use_camera) const
{
	bool ret = true;
	float scale = Engine::GetInstance().window->GetScale();

	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	SDL_SetRenderDrawColor(renderer, r, g, b, a);

	int result = -1;
	SDL_FPoint points[360];

	float factor = (float)M_PI / 180.0f;

	float cx = std::round((use_camera ? camera.x : 0.0f) + x * scale);
	float cy = std::round((use_camera ? camera.y : 0.0f) + y * scale);

	for (int i = 0; i < 360; ++i)
	{
		points[i].x = cx + (float)(radius * cos(i * factor));
		points[i].y = cy + (float)(radius * sin(i * factor));
	}

	result = SDL_RenderPoints(renderer, points, 360) ? 0 : -1;

	if (result != 0)
	{
		LOG("Cannot draw quad to screen. SDL_RenderPoints error: %s", SDL_GetError());
		ret = false;
	}

	return ret;
}

// L19: TODO 4: True if a rectangle in world coordinates is inside the camera view
bool Render::IsOnScreenWorldRect(SDL_Rect rect, int marginH, int marginV) const
{
	bool result = false;
	float scale = Engine::GetInstance().window->GetScale();

	// --- 1. Compute camera rectangle in WORLD space ---

	// camera.x and camera.y are render offsets (negative world position),
	// so we negate them to get the camera position in world coordinates.
	// The margin expands the camera rectangle to activate objects earlier.
	float camLeft = -camera.x / scale - marginH;
	float camTop = -camera.y / scale - marginV;

	// Right and bottom edges of the camera rectangle
	float camRight = camLeft + camera.w + marginH * 2;
	float camBottom = camTop + camera.h + marginV * 2;

	// --- 2. Compute object rectangle in WORLD space ---

	float objLeft = rect.x;
	float objTop = rect.y;
	float objRight = rect.x + rect.w;
	float objBottom = rect.y + rect.h;

	// --- 3. Axis-Aligned Bounding Box (AABB) overlap test ---

	result = objRight >= camLeft &&
			objLeft <= camRight &&
			objBottom >= camTop &&
			objTop <= camBottom;

	return result;
}

// L16: Changing the size discards the cached glyphs, so only do it when needed
void Render::SetFontSize(float size) const
{
	if (TTF_GetFontSize(font) != size && !TTF_SetFontSize(font, size))
	{
		LOG("SetFontSize: TTF_SetFontSize failed: %s", SDL_GetError());
	}
}

// L16: Size in pixels of a text drawn at this font size, before scaling
bool Render::GetTextSize(const char* text, int& w, int& h, float size) const
{
	w = 0;
	h = 0;

	if (!font || !text) return false;

	SetFontSize(size);

	// SDL3_ttf: length can be 0 for null-terminated strings
	if (!TTF_GetStringSize(font, text, 0, &w, &h))
	{
		LOG("GetTextSize: TTF_GetStringSize failed: %s", SDL_GetError());
		return false;
	}

	return true;
}

// L16: Draw a text in screen space using SDL3_ttf
bool Render::DrawText(const char* text, int x, int y, int w, int h, SDL_Color color, float size) const
{
	if (!font || !renderer || !text)
	{
		LOG("DrawText: invalid font/renderer/text");
		return false;
	}

	SetFontSize(size);

	// Render the text to a surface
	// SDL3_ttf: length can be 0 for null-terminated strings
	SDL_Surface* surface = TTF_RenderText_Solid(font, text, 0, color);
	if (!surface)
	{
		LOG("DrawText: TTF_RenderText_Solid failed: %s", SDL_GetError());
		return false;
	}

	// Create a texture from the surface
	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
	if (!texture)
	{
		LOG("DrawText: SDL_CreateTextureFromSurface failed: %s", SDL_GetError());
		SDL_DestroySurface(surface);
		return false;
	}

	SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);

	float scale = Engine::GetInstance().window.get()->GetScale();

	// If w,h are 0, use the natural size of the text
	float fw = surface->w * scale;
	if (w > 0)
	{
		fw = w * scale;
	}

	float fh = surface->h * scale;
	if (h > 0)
	{
		fh = h * scale;
	}

	SDL_FRect dstrect = { std::round(x * scale), std::round(y * scale), fw, fh };

	bool ret = true;
	if (!SDL_RenderTexture(renderer, texture, nullptr, &dstrect))
	{
		LOG("DrawText: SDL_RenderTexture failed: %s", SDL_GetError());
		ret = false;
	}

	SDL_DestroyTexture(texture);
	SDL_DestroySurface(surface);

	return ret;
}
