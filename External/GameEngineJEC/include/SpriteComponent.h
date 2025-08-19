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

/**
 * @brief スプライト描画コンポーネント
 */
class SpriteComponent : public Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param drawOrder 描画順
     */
    SpriteComponent(class Actor* owner, int drawOrder = 100);

    /**
     * @brief デストラクタ
     */
    ~SpriteComponent();

    /**
     * @brief スプライト描画
     * @param shader シェーダ
     */
    virtual void Draw(class Shader* shader);

    /**
     * @brief テクスチャ設定
     * @param texture テクスチャ
     */
    virtual void SetTexture(class Texture* texture);

    /**
     * @brief 描画順取得
     * @return 描画順
     */
    int GetDrawOrder() const { return mDrawOrder; }

    /**
     * @brief 可視設定
     * @param visible 可視かどうか
     */
    void SetVisible(bool visible) { mVisible = visible; }

    /**
     * @brief 可視判定
     * @return 可視ならtrue
     */
    bool GetVisible() const { return mVisible; }

    /**
     * @brief スプライト矩形設定
     * @param width 幅
     * @param height 高さ
     */
    void SetRect(float width, float height) { mWidth = width; mHeight = height; }

    /**
     * @brief スプライト矩形・テクスチャ範囲設定
     * @param width 幅
     * @param height 高さ
     * @param textTopLeft テクスチャ左上
     * @param TexWidth テクスチャ幅
     */
    void SetRect(float width, float height, const Vector2& textTopLeft, const Vector2& TexWidth);

protected:
    /**
     * @brief テクスチャ
     */
    class Texture* mTexture;

    /**
     * @brief 描画順
     */
    int mDrawOrder;

    /**
     * @brief 幅
     */
    float mWidth;

    /**
     * @brief 高さ
     */
    float mHeight;

    /**
     * @brief 可視フラグ
     */
    bool mVisible;

    /**
     * @brief テクスチャ幅
     */
    float mTexWidth;

    /**
     * @brief テクスチャ高さ
     */
    float mTexHeight;

    /**
     * @brief 頂点配列
     */
    class VertexArray* mSpriteVerts;
};
