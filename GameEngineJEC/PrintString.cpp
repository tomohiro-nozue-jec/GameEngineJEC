// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "PrintString.h"
#include "Texture.h"
#include "Shader.h"
#include "Game.h"
#include "Renderer.h"
#include "Font.h"

PrintString::PrintString(Game* game)
	:mGame(game)
	,mText(nullptr)
	,mPos(Vector2::Zero)
	,mColor(Color::White)
	,mSize(30)
{
	mGame->AddPrintString(this);
	// Add to UI Stack
	mFont = mGame->GetFont("Assets/Corporate-Mincho-ver2.ttf");
}

PrintString::~PrintString()
{
	mGame->RemovePrintString(this);

	if (mText)
	{
		mText->Unload();
		delete mText;
	}
}


void PrintString::Draw(Shader* shader)
{
	// Draw title (if exists)
	if (mText)
	{
		DrawTexture(shader, mText);
	}
}


void PrintString::DrawTexture(class Shader* shader, class Texture* texture, float scale, bool flipY)
{
	// Scale the quad by the width/height of texture
	// and flip the y if we need to
	float yScale = static_cast<float>(texture->GetHeight()) * scale;
	if (flipY) { yScale *= -1.0f; }
	Matrix4 scaleMat = Matrix4::CreateScale(
		static_cast<float>(texture->GetWidth()) * scale,
		yScale,
		1.0f);

	// Translate to position on screen
	Matrix4 transMat = Matrix4::CreateTranslation( Vector3(mPos.x+ texture->GetWidth()*scale/2.f, mPos.y - yScale/2.f, 0.0f));

	// Set world transform
	Matrix4 world = scaleMat * transMat;
	shader->SetMatrixUniform("uWorldTransform", world);
	// Set current texture
	texture->SetActive();
	// Draw quad
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
}

void PrintString::SetString(const std::string& str, const Vector2& pos, const Vector3& color, int pointSize)
{
	if (!mGame) return;

	mPos = Vector2(pos.x- mGame->GetRenderer()->GetScreenWidth() / 2.f, pos.y*(-1) + mGame->GetRenderer()->GetScreenHeight() / 2.f);
	mColor = color;
	mSize = pointSize;

	if (mText)
	{
		mText->Unload();
		delete mText;
	}
	mText = mFont->RenderTextEx(str.c_str(), mColor, mSize);
}
