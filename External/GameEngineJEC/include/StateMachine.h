// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

/**
 * @brief ステートマシン基底クラス
 */
class StateMachine
{
public:
    /**
     * @brief コンストラクタ
     */
    StateMachine() = default;

    /**
     * @brief デストラクタ
     */
    virtual ~StateMachine() = default;

    /**
     * @brief ステート固有の更新処理
     * @param deltaTime 経過時間
     */
    virtual void Update(float deltaTime) = 0;

    /**
     * @brief ステート遷移時の初期化
     */
    virtual void OnEnter() = 0;

    /**
     * @brief ステート終了時の処理
     */
    virtual void OnExit() = 0;

    /**
     * @brief ステート名取得
     * @return ステート名
     */
    virtual const char* GetName() const = 0;
};

/**
 * @brief アニメーション用ステートマシン
 */
class AnimationStateMachine : public StateMachine
{
public:
    /**
     * @brief コンストラクタ
     * @param owner オーナー
     * @param anim アニメーション
     */
    AnimationStateMachine(class AnimationControllerComponent* owner, class Animation const* anim)
        : mOwner(owner), mAnim(anim) {}

protected:
    /**
     * @brief オーナー
     */
    class AnimationControllerComponent* mOwner{nullptr};
    /**
     * @brief アニメーション
     */
    class Animation const* mAnim{nullptr};
};

/**
 * @brief AI用ステートマシン
 */
class AIStateMachine : public StateMachine
{
public:
	AIStateMachine(class AIControllerComponent* owner)
		: mOwner(owner)
	{
	}
protected:
	class AIControllerComponent* mOwner;
};
