// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
//
// Add OnCollision* By Tomohiro Nozue
// Add OnTrigger* By Tomohiro Nozue
// ----------------------------------------------------------------

#include "Component.h"
#include "Actor.h"

/**
 * @brief Componentのコンストラクタ
 * @param owner 保持者であるアクター
 * @param updateOrder 更新処理の優先順位
 */
Component::Component(Actor* owner, int updateOrder)
    : mOwner(owner)
    , mUpdateOrder(updateOrder)
    , mName("")
    , mIsActive(true)
{
    // アクターのコンポーネントリストに追加
    mOwner->AddComponent(this);
}

/**
 * @brief Componentのデストラクタ
 */
Component::~Component()
{
    // アクターのコンポーネントリストから削除
    mOwner->RemoveComponent(this);
}
