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

/**
 * @file PrintString.cpp
 * @brief 画面上に文字列を描画するクラスの実装
 */

/**
 * @brief PrintStringのコンストラクタ
 * @param game ゲームインスタンス
 */
PrintString::PrintString(Game* game)
	: mGame(game)
	, mText(nullptr)
	, mPos(Vector2::Zero)
	, mColor(Color::White)
	, mSize(30)
	, mFont(nullptr)
{
	mGame->AddPrintString(this);
	mFont = mGame->GetFont("Assets/Corporate-Mincho-ver2.ttf");
}

/**
 * @brief PrintStringのデストラクタ
 */
PrintString::~PrintString()
{
	mGame->RemovePrintString(this);
	if (mText)
	{
		mText->Unload();
		delete mText;
	}
}

/**
 * @brief 文字列を描画
 * @param shader 使用するシェーダ
 */
void PrintString::Draw(Shader* shader)
{
	if (mText)
	{
		DrawTexture(shader, mText);
	}
}

/**
 * @brief テクスチャを描画
 * @param shader 使用するシェーダ
 * @param texture 描画するテクスチャ
 * @param scale スケール
 * @param flipY Y軸反転
 */
void PrintString::DrawTexture(class Shader* shader, class Texture* texture, float scale, bool flipY)
{
	float yScale = static_cast<float>(texture->GetHeight()) * scale;
	if (flipY) { yScale *= -1.0f; }
	Matrix4 scaleMat = Matrix4::CreateScale(
		static_cast<float>(texture->GetWidth()) * scale,
		yScale,
		1.0f);

	Matrix4 transMat = Matrix4::CreateTranslation(
		Vector3(mPos.x + texture->GetWidth() * scale / 2.f, mPos.y - yScale / 2.f, 0.0f));

	Matrix4 world = scaleMat * transMat;
	shader->SetMatrixUniform("uWorldTransform", world);
	texture->SetActive();
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
}

/**
 * @brief 文字列を設定
 * @param str 表示する文字列
 * @param pos 表示位置
 * @param color 文字色
 * @param pointSize フォントサイズ
 */
void PrintString::SetString(const std::string& str, const Vector2& pos, const Vector3& color, int pointSize)
{
	if (!mGame) return;

	mPos = Vector2(pos.x - mGame->GetRenderer()->GetScreenWidth() / 2.f, pos.y * (-1) + mGame->GetRenderer()->GetScreenHeight() / 2.f);
	mColor = color;
	mSize = pointSize;

	if (mText)
	{
		mText->Unload();
		delete mText;
	}
	mText = mFont->RenderTextEx(str.c_str(), mColor, mSize);
}
