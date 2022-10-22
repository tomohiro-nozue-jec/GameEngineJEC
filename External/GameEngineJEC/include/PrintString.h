// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "JecMath.h"
#include <cstdint>
#include <string>
#include <functional>
#include <vector>


class PrintString
{
public:
	PrintString(class Game* game);
	virtual ~PrintString();

	// UIScreen subclasses can override these
	virtual void Draw(class Shader* shader);
	void SetString(const std::string& str, const Vector2& pos= Vector2::Zero, const Vector3& color = Color::White, int pointSize = 30);

protected:
	// Helper to draw a texture
	void DrawTexture(class Shader* shader, class Texture* texture, float scale = 1.0f, bool flipY = false);

	class Game* mGame;
	
	class Font* mFont;
	class Texture* mText;
	class Vector2 mPos;
	class Vector3 mColor;
	int mSize;

};
