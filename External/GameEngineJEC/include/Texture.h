// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <string>

/**
 * @brief テクスチャ管理クラス
 */
class Texture
{
public:
    /**
     * @brief コンストラクタ
     */
    Texture();

    /**
     * @brief デストラクタ
     */
    ~Texture();

    /**
     * @brief テクスチャのロード
     * @param fileName ファイル名
     * @return 成功時true
     */
    bool Load(const std::string& fileName);

    /**
     * @brief テクスチャのアンロード
     */
    void Unload();

    /**
     * @brief SDL_Surfaceからテクスチャ生成
     * @param surface SDLサーフェス
     */
    void CreateFromSurface(struct SDL_Surface* surface);

    /**
     * @brief レンダリング用テクスチャ生成
     * @param width 幅
     * @param height 高さ
     * @param format フォーマット
     */
    void CreateForRendering(int width, int height, unsigned int format);

    /**
     * @brief シャドウマップ用テクスチャ生成
     * @param width 幅
     * @param height 高さ
     * @param format フォーマット
     */
    void CreateForDepthShadowRendering(int width, int height, unsigned int format);

    /**
     * @brief テクスチャをアクティブにする
     * @param index テクスチャユニット
     */
    void SetActive(int index = 0);

    /**
     * @brief テクスチャ幅取得
     * @return 幅
     */
    int GetWidth() const { return mWidth; }

    /**
     * @brief テクスチャ高さ取得
     * @return 高さ
     */
    int GetHeight() const { return mHeight; }

    /**
     * @brief テクスチャID取得
     * @return テクスチャID
     */
    unsigned int GetTextureID() const { return mTextureID; }

private:
    /**
     * @brief テクスチャID
     */
    unsigned int mTextureID{0};
    /**
     * @brief テクスチャ幅
     */
    int mWidth{0};
    /**
     * @brief テクスチャ高さ
     */
    int mHeight{0};
};
