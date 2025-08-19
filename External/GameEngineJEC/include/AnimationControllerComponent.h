// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "StateMachineControllerComponent.h"

/**
 * @brief アニメーション制御用コンポーネント
 */
class AnimationControllerComponent : public StateMachineControllerComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner アクターインスタンスのポインタ
     * @param updateOrder 更新処理の優先順位
     */
    AnimationControllerComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    virtual ~AnimationControllerComponent();

    /**
     * @brief アニメーションコントローラ初期化
     * @param skeleton スケルトン
     * @param skeleMechComp スケルタルメッシュコンポーネント
     */
    void InitAnimationController(const class Skeleton* skeleton = nullptr, class SkeletalMeshComponent* skeleMechComp = nullptr);

    /**
     * @brief スケルトンを設定
     * @param sk スケルトン
     */
    void SetSkeleton(const class Skeleton* sk) { mSkeleton = sk; }

    /**
     * @brief スケルトンを取得
     * @return スケルトン
     */
    const class Skeleton* GetSkeleton() const { return mSkeleton; }

    /**
     * @brief スケルタルメッシュコンポーネントを取得
     * @return スケルタルメッシュコンポーネント
     */
    class SkeletalMeshComponent* GetSkeletalMeshComponent() const { return mSkeleMechComp; }

    /**
     * @brief 状態マシンを生成
     * @tparam TStateMachine 状態マシンクラス
     * @param anim アニメーション
     */
    template<class TStateMachine>
    void CreateStateMachine(const class Animation* anim)
    {
        this->RegisterState(new TStateMachine(this, anim));
    }

protected:
    /**
     * @brief スケルトン
     */
    const class Skeleton* mSkeleton;

    /**
     * @brief スケルタルメッシュコンポーネント
     */
    class SkeletalMeshComponent* mSkeleMechComp;
};
