// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Font.h"
#include "Texture.h"
#include <vector>
#include "Game.h"
#include <windows.h>

#define BUFSIZE  256
static char* SJIStoUTF8(const char* szSJIS, char* bufUTF8, int size) {
	wchar_t bufUnicode[BUFSIZE];
	int lenUnicode = MultiByteToWideChar(CP_ACP, 0, szSJIS, strlen(szSJIS) + 1, bufUnicode, BUFSIZE);
	WideCharToMultiByte(CP_UTF8, 0, bufUnicode, lenUnicode, bufUTF8, size, NULL, NULL);
	return bufUTF8;
}
static char* UTF8toSJIS(const char* szUTF8, char* bufSJIS, int size) {
	wchar_t bufUnicode[BUFSIZE];
	int lenUnicode = MultiByteToWideChar(CP_UTF8, 0, szUTF8, strlen(szUTF8) + 1, bufUnicode, BUFSIZE);
	WideCharToMultiByte(CP_ACP, 0, bufUnicode, lenUnicode, bufSJIS, size, NULL, NULL);
	return bufSJIS;
}

Font::Font(class Game* game)
	:mGame(game)
{
	
}

Font::~Font()
{
	
}

bool Font::Load(const std::string& fileName)
{
	// We support these font sizes
	std::vector<int> fontSizes = {
		8, 9,
		10, 11, 12, 14, 16, 18,
		20, 22, 24, 26, 28,
		30, 32, 34, 36, 38,
		40, 42, 44, 46, 48,
		52, 56,
		60, 64, 68,
		72
	};
	
	for (auto& size : fontSizes)
	{
		TTF_Font* font = TTF_OpenFont(fileName.c_str(), size);
		if (font == nullptr)
		{
			SDL_Log("Failed to load font %s in size %d", fileName.c_str(), size);
			return false;
		}
		mFontData.emplace(size, font);
	}
	return true;
}

void Font::Unload()
{
	for (auto& font : mFontData)
	{
		TTF_CloseFont(font.second);
	}
}

Texture* Font::RenderText(const std::string& textKey,
						  const Vector3& color /*= Color::White*/,
						  int pointSize /*= 24*/)
{
	Texture* texture = nullptr;
	
	// Convert to SDL_Color
	SDL_Color sdlColor;
	sdlColor.r = static_cast<Uint8>(color.x * 255);
	sdlColor.g = static_cast<Uint8>(color.y * 255);
	sdlColor.b = static_cast<Uint8>(color.z * 255);
	sdlColor.a = 255;
	
	// Find the font data for this point size
	auto iter = mFontData.find(pointSize);
	if (iter != mFontData.end())
	{
		TTF_Font* font = iter->second;
		const std::string& actualText = mGame->GetText(textKey);
		// Draw this to a surface (blended for alpha)
		SDL_Surface* surf = TTF_RenderUTF8_Blended(font, actualText.c_str(), sdlColor);
		if (surf != nullptr)
		{
			// Convert from surface to texture
			texture = new Texture();
			texture->CreateFromSurface(surf);
			SDL_FreeSurface(surf);
		}
	}
	else
	{
		SDL_Log("Point size %d is unsupported", pointSize);
	}
	
	return texture;
}

Texture* Font::RenderTextEx(const std::string& actualText,
	const Vector3& color /*= Color::White*/,
	int pointSize /*= 24*/)
{
	Texture* texture = nullptr;

	// Convert to SDL_Color
	SDL_Color sdlColor;
	sdlColor.r = static_cast<Uint8>(color.x * 255);
	sdlColor.g = static_cast<Uint8>(color.y * 255);
	sdlColor.b = static_cast<Uint8>(color.z * 255);
	sdlColor.a = 255;

	// Find the font data for this point size
	auto iter = mFontData.find(pointSize);
	if (iter != mFontData.end())
	{
		TTF_Font* font = iter->second;

#if 0
		// Draw this to a surface (blended for alpha)
		SDL_Surface* surf = TTF_RenderUTF8_Blended(font, actualText.c_str(), sdlColor);
#else
		const char* szSJIS = actualText.c_str();
		char buf[256];
		char* szUTF8 = SJIStoUTF8(szSJIS, buf, 255);
		SDL_Surface* surf = TTF_RenderUTF8_Blended(font, szUTF8, sdlColor);
#endif
		if (surf != nullptr)
		{
			// Convert from surface to texture
			texture = new Texture();
			texture->CreateFromSurface(surf);
			SDL_FreeSurface(surf);
		}
	}
	else
	{
		SDL_Log("Point size %d is unsupported", pointSize);
	}

	return texture;
}

