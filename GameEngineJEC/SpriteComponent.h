// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"
#include "SDL/SDL.h"
#include "JecMath.h"

class SpriteComponent : public Component
{
public:
	// (Lower draw order corresponds with further back)
	SpriteComponent(class Actor* owner, int drawOrder = 100);
	~SpriteComponent();

	virtual void Draw(class Shader* shader);
	virtual void SetTexture(class Texture* texture);

	int GetDrawOrder() const { return mDrawOrder; }

	void SetVisible(bool visible) { mVisible = visible; }
	bool GetVisible() const { return mVisible; }

	void SetRect(float width, float height) { mWidth = width; mHeight = height; }
	void SetRect(float width, float height, const Vector2 &textTopLeft, const Vector2 &TexWidth);


protected:
	class Texture* mTexture;
	int mDrawOrder;
	float mWidth;
	float mHeight;
	bool mVisible;

	float mTexWidth;
	float mTexHeight;

	class VertexArray* mSpriteVerts;
};
