// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "SpriteComponent.h"
#include "Texture.h"
#include "Shader.h"
#include "Actor.h"
#include "Game.h"
#include "Renderer.h"
#include "VertexArray.h"


SpriteComponent::SpriteComponent(Actor* owner, int drawOrder)
	:Component(owner)
	,mTexture(nullptr)
	,mDrawOrder(drawOrder)
	,mWidth(0)
	,mHeight(0)
	,mVisible(true)
	,mSpriteVerts(nullptr)
{
	mOwner->GetGame()->GetRenderer()->AddSprite(this);

}

SpriteComponent::~SpriteComponent()
{
	if(mSpriteVerts)
		delete mSpriteVerts;
	mOwner->GetGame()->GetRenderer()->RemoveSprite(this);
}

void SpriteComponent::Draw(Shader* shader)
{
	if(mSpriteVerts)
		mSpriteVerts->SetActive();

	if (mTexture)
	{
		// Scale the quad by the width/height of texture
		Matrix4 scaleMat = Matrix4::CreateScale(
			mWidth,
			mHeight,
			1.0f);
		
		Matrix4 world = scaleMat * mOwner->GetWorldTransform();
		
		// Since all sprites use the same shader/vertices,
		// the game first sets them active before any sprite draws
		
		// Set world transform
		shader->SetMatrixUniform("uWorldTransform", world);
		// Set current texture
		mTexture->SetActive();

		// Draw quad
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
	}
}

void SpriteComponent::SetTexture(Texture* texture)
{
	mTexture = texture;
	mWidth = static_cast<float>(texture->GetWidth());
	mHeight = static_cast<float>(texture->GetHeight());
}

void SpriteComponent::SetRect(float width, float height, const Vector2& topLeft, const Vector2& bottomRight)
{
	mWidth = width;
	mHeight = height;

	float vertices[] = {
		-0.5f, 0.5f, 0.f, 0.f, 0.f, 0.0f, topLeft.x, topLeft.y, // top left
		0.5f, 0.5f, 0.f, 0.f, 0.f, 0.0f, bottomRight.x, topLeft.y, // top right
		0.5f,-0.5f, 0.f, 0.f, 0.f, 0.0f, bottomRight.x, bottomRight.y, // bottom right
		-0.5f,-0.5f, 0.f, 0.f, 0.f, 0.0f, topLeft.x, bottomRight.y  // bottom left
	};

	unsigned int indices[] = {
		0, 1, 2,
		2, 3, 0
	};

	if (mSpriteVerts == nullptr)
		mSpriteVerts = new VertexArray(vertices, 4, VertexArray::PosNormTex, indices, 6);
}
