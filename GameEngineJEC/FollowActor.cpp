// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro.Nozue
// Copyright (C) 2022 Tomohiro.Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Actor.h"
#include "FollowCamera.h"
#include "MeshComponent.h"
#include "SkeletalMeshComponent.h"
#include "CharacterMoveComponent.h"
#include "FollowActor.h"

/**
 * @brief 追従アクターのコンストラクタ
 * @param game Gameインスタンス
 * @param parent 親アクター（nullptr可）
 *
 * mCameraComp, mMeshComp, mCharMoveCompの初期化を行う。
 * カメラは理想位置へスナップする。
 */
FollowActor::FollowActor(Game* game, Actor* parent)
    : Actor(game, parent)
    , mMeshComp(nullptr)
    , mCharMoveComp(nullptr)
{
    mCameraComp = CreateComponent<FollowCamera>();
    mCameraComp->SnapToIdeal();
}

/**
 * @brief 入力処理
 * @param state 入力状態
 */
void FollowActor::ActorInput(const struct InputState& state)
{
    // 入力処理（未実装）
}

/**
 * @brief メッシュの可視状態を設定
 * @param visible 可視かどうか
 */
void FollowActor::SetVisible(bool visible)
{
    mMeshComp->SetVisible(visible);
}