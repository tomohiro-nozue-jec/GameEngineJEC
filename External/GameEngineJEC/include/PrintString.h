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

/**
 * @brief 文字列描画クラス
 * ゲーム画面上にテキストを描画する機能を提供する
 */
class PrintString
{
public:
	/**
	 * @brief コンストラクタ
	 * @param game Gameインスタンス
	 */
	PrintString(class Game* game);

	/**
	 * @brief デストラクタ
	 */
	virtual ~PrintString();

	/**
	 * @brief 文字列を描画する
	 * @param shader 使用するシェーダ
	 */
	virtual void Draw(class Shader* shader);

	/**
	 * @brief 描画する文字列・位置・色・サイズを設定
	 * @param str 描画する文字列
	 * @param pos 文字列の描画位置（デフォルト: Vector2::Zero）
	 * @param color 文字色（デフォルト: Color::White）
	 * @param pointSize フォントサイズ（デフォルト: 30）
	 */
	void SetString(const std::string& str, const Vector2& pos = Vector2::Zero, const Vector3& color = Color::White, int pointSize = 30);

protected:
	/**
	 * @brief テクスチャ描画のヘルパー
	 * @param shader 使用するシェーダ
	 * @param texture 描画するテクスチャ
	 * @param scale スケール（デフォルト: 1.0）
	 * @param flipY Y軸反転（デフォルト: false）
	 */
	void DrawTexture(class Shader* shader, class Texture* texture, float scale = 1.0f, bool flipY = false);

	/**
	 * @brief 親Gameインスタンス
	 */
	class Game* mGame;

	/**
	 * @brief フォント管理クラス
	 */
	class Font* mFont;

	/**
	 * @brief 描画用テキストテクスチャ
	 */
	class Texture* mText;

	/**
	 * @brief 文字列の描画位置
	 */
	class Vector2 mPos;

	/**
	 * @brief 文字色
	 */
	class Vector3 mColor;

	/**
	 * @brief フォントサイズ
	 */
	int mSize;
};