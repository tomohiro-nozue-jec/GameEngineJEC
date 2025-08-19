// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "MeshComponent.h"
#include "MatrixPalette.h"

/**
 * @brief スケルタルメッシュコンポーネント
 */
class SkeletalMeshComponent : public MeshComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     * @param parent 親コンポーネント
     */
    SkeletalMeshComponent(class Actor* owner, int updateOrder = 100, SceneComponent* parent = nullptr);

    /**
     * @brief メッシュ描画
     * @param shader シェーダ
     */
    void Draw(class Shader* shader) override;

    /**
     * @brief 更新処理
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime) override;

    /**
     * @brief スケルトン設定
     * @param sk スケルトン
     */
    void SetSkeleton(const class Skeleton* sk) { mSkeleton = sk; }

    /**
     * @brief ループ再生設定
     * @param isLoop ループするか
     */
    void SetIsLoop(bool isLoop) { mIsLoop = isLoop; }

    /**
     * @brief アニメーション再生
     * @param anim アニメーション
     * @param playRate 再生速度
     * @return アニメーション長
     */
    float PlayAnimation(const class Animation* anim, float playRate = 1.0f);

protected:
    /**
     * @brief マトリクスパレット計算
     */
    void ComputeMatrixPalette();

    /**
     * @brief マトリクスパレット
     */
    MatrixPalette mPalette;

    /**
     * @brief スケルトン
     */
    const class Skeleton* mSkeleton;

    /**
     * @brief アニメーション
     */
    const class Animation* mAnimation;

    /**
     * @brief アニメーション再生速度
     */
    float mAnimPlayRate;

    /**
     * @brief アニメーション再生時間
     */
    float mAnimTime;

    /**
     * @brief ループ再生フラグ
     */
    bool  mIsLoop;
};
