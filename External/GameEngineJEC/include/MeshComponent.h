// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "SceneComponent.h"
#include "JecMath.h"
#include <cstddef>

/**
 * @brief メッシュコンポーネント
 */
class MeshComponent : public SceneComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     * @param parent 親コンポーネント
     */
    MeshComponent(class Actor* owner, int updateOrder = 100, SceneComponent *parent= nullptr);

    /**
     * @brief デストラクタ
     */
    ~MeshComponent();

    /**
     * @brief 初期化処理
     */
    void Start() override;

    /**
     * @brief メッシュ描画
     * @param shader シェーダ
     */
    virtual void Draw(class Shader* shader);

    /**
     * @brief メッシュ設定
     * @param mesh メッシュ
     */
    virtual void SetMesh(class Mesh* mesh);

    /**
     * @brief テクスチャインデックス設定
     * @param index インデックス
     */
    void SetTextureIndex(size_t index) { mTextureIndex = index; }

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
     * @brief スケルタル判定
     * @return スケルタルならtrue
     */
    bool GetIsSkeletal() const { return mIsSkeletal; }

protected:
    /**
     * @brief メッシュ
     */
    class Mesh* mMesh;

    /**
     * @brief テクスチャインデックス
     */
    size_t mTextureIndex;

    /**
     * @brief 可視フラグ
     */
    bool mVisible;

    /**
     * @brief スケルタルフラグ
     */
    bool mIsSkeletal;
};
