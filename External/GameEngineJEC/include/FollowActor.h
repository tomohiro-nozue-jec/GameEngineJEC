// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro.Nozue
// Copyright (C) 2022 Tomohiro.Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

/**
 * @brief 追従アクター
 * カメラ・メッシュ・移動コンポーネントを持ち、他アクターや視点に追従する機能を提供する
 */
class FollowActor : public Actor
{
public:
    /**
     * @brief コンストラクタ
     * @param game Gameインスタンス
     * @param parent 親アクター（nullptr可）
     */
    FollowActor(class Game* game, Actor* parent = nullptr);

    /**
     * @brief 入力処理
     * @param state 入力状態
     */
    virtual void ActorInput(const struct InputState& state);

    /**
     * @brief 可視設定
     * @param visible 可視かどうか
     */
    void SetVisible(bool visible);

protected:
    /**
     * @brief 追従カメラコンポーネント
     */
    class FollowCamera* mCameraComp;

    /**
     * @brief スケルタルメッシュコンポーネント
     */
    class SkeletalMeshComponent* mMeshComp;

    /**
     * @brief キャラクター移動コンポーネント
     */
    class CharacterMoveComponent* mCharMoveComp;
};