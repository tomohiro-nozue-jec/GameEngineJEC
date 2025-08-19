// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <string>
#include <unordered_map>
#include <SDL/SDL_ttf.h>
#include "JecMath.h"

/**
 * @brief フォント管理クラス
 */
class Font
{
public:
    /**
     * @brief コンストラクタ
     * @param game 親Gameインスタンス
     */
    Font(class Game* game);
    /**
     * @brief デストラクタ
     */
    ~Font();
    
    /**
     * @brief フォントファイルのロード
     * @param fileName ファイル名
     * @return 成功時true
     */
    bool Load(const std::string& fileName);
    /**
     * @brief フォントデータのアンロード
     */
    void Unload();
    
    /**
     * @brief テキストをテクスチャとして描画
     * @param textKey テキストキー
     * @param color 色
     * @param pointSize フォントサイズ
     * @return テクスチャ
     */
    class Texture* RenderText(const std::string& textKey,
                              const Vector3& color = Color::White,
                              int pointSize = 30);
    /**
     * @brief 任意テキストをテクスチャとして描画
     * @param actualText 実際のテキスト
     * @param color 色
     * @param pointSize フォントサイズ
     * @return テクスチャ
     */
    class Texture* RenderTextEx(const std::string& actualText,
        const Vector3& color = Color::White,
        int pointSize = 30);
private:
    /** @brief サイズごとのフォントデータ */
    std::unordered_map<int, TTF_Font*> mFontData;
    /** @brief 親Gameインスタンス */
    class Game* mGame;
};
