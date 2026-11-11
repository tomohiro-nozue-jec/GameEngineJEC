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

#include "Actor.h"
#include "Game.h"
#include "Component.h"
#include "InputSystem.h"
#include <algorithm>

/**
 * @brief Actorのコンストラクタ
 * @param game Gameインスタンス
 * @param parent 親アクター
 */
Actor::Actor(Game* game, Actor* parent)
    : mState(EActive)
    , mLayer("Default")
    , mComponents{}
    , mGame(game)
    , mRootComponent(nullptr)
    , mName("")
    , mRecomputeWorldTransform(true)
{
    mGame->AddActor(this);
    mRootComponent = CreateComponent<SceneComponent>();
    if (parent)
    {
        mRootComponent->SetParent(parent->GetRootComponent());
    }
}

/**
 * @brief Actorのデストラクタ
 */
Actor::~Actor()
{
    // 親がいたら自分（子）を親から分離
    mRootComponent->ClearParent();
    // 子のアクターがいたら、子のアクターは切り離す
    mRootComponent->ClearChilds();

    mGame->RemoveActor(this);

    // コンポーネントの削除
    while (!mComponents.empty())
    {
        delete mComponents.back();
    }
}

/**
 * @brief アクターの初期化処理
 */
void Actor::Start()
{
    StartActor();
    StartComponents();
}

/**
 * @brief 入力処理
 */
void Actor::ProcessInput()
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->ProcessInput();
    }
}

/**
 * @brief アクターの更新処理
 * @param deltaTime 経過時間
 */
void Actor::Update(float deltaTime)
{
    if (mState == EActive)
    {
        ComputeWorldTransform();

        UpdateComponents(deltaTime);
        UpdateActor(deltaTime);

        ComputeWorldTransform();
    }
}

/**
 * @brief アクターの後処理更新
 * @param deltaTime 経過時間
 */
void Actor::UpdateAfter(float deltaTime)
{
    if (mState == EActive)
    {
        ComputeWorldTransform();

        UpdateAfterComponents(deltaTime);
        UpdateAfterActor(deltaTime);

        ComputeWorldTransform();
    }
}

/**
 * @brief 全コンポーネントのStartを呼ぶ
 */
void Actor::StartComponents()
{
    for (auto* comp : mComponents)
    {
        comp->Start();
    }
}

/**
 * @brief 全コンポーネントのUpdateを呼ぶ
 * @param deltaTime 経過時間
 */
void Actor::UpdateComponents(float deltaTime)
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->Update(deltaTime);
    }
}

/**
 * @brief 全コンポーネントのUpdateAfterを呼ぶ
 * @param deltaTime 経過時間
 */
void Actor::UpdateAfterComponents(float deltaTime)
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->UpdateAfter(deltaTime);
    }
}

/**
 * @brief ルートコンポーネントを設定
 * @param component 新しいルート
 */
void Actor::SetRootComponent(SceneComponent* component)
{
    auto childs = mRootComponent->GetChilds();
    for (auto* child : childs)
    {
        if (child != component)
            child->SetParent(component);
    }
    if (mRootComponent->GetParent())
    {
        component->SetParent(mRootComponent->GetParent());
        mRootComponent->GetParent()->DeleteChild(mRootComponent);
    }
    else
    {
        component->SetParentNull();
    }

    component->SetPosition(mRootComponent->GetPosition());
    component->SetRotation(mRootComponent->GetRotation());
    component->SetScale(mRootComponent->GetScale());
    RemoveComponent(mRootComponent);

    mRootComponent = component;
}

/**
 * @brief 指定方向に回転
 * @param forward 向きたい方向
 * @param up 上方向
 */
void Actor::RotateToNewForward(const Vector3& forward, const Vector3& up)
{
    if (!mRootComponent) return;
    mRootComponent->RotateToNewForward(forward, up);
    mRecomputeWorldTransform = true; // これを忘れない
}

/**
 * @brief ワールド行列を計算
 */
void Actor::ComputeWorldTransform()
{
    if (mRecomputeWorldTransform)
    {
        mRecomputeWorldTransform = false;
        mRootComponent->ComputeWorldTransform();

        // コンポーネントにワールド行列更新を通知
        for (auto* comp : mComponents)
        {
            if (comp->GetActive())
                comp->OnUpdateWorldTransform();
        }
    }
}

/**
 * @brief コンポーネントを追加
 * @param component 追加するコンポーネント
 */
void Actor::AddComponent(Component* component)
{
    int myOrder = component->GetUpdateOrder();
    auto iter = std::ranges::find_if(mComponents, [myOrder](const auto* c) {
        return myOrder < c->GetUpdateOrder();
    });
    mComponents.insert(iter, component);
}

/**
 * @brief コンポーネントを削除
 * @param component 削除するコンポーネント
 */
void Actor::RemoveComponent(Component* component)
{
    auto iter = std::ranges::find(mComponents, component);
    if (iter != mComponents.end())
    {
        mComponents.erase(iter);
    }
}

// --- 衝突・トリガーイベント ---

/**
 * @brief 他のコライダと接触したとき
 * @param other 衝突イベントデータ
 */
void Actor::OnCollisionEnter(const Collision& other)
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->OnCollisionEnter(other);
    }
}

/**
 * @brief 他のコライダと接触中のとき
 */
void Actor::OnCollisionStay()
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->OnCollisionStay();
    }
}

/**
 * @brief 他のコライダと離れたとき
 * @param other 衝突イベントデータ
 */
void Actor::OnCollisionExit(const Collision& other)
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->OnCollisionExit(other);
    }
}

/**
 * @brief 他のトリガーコリジョンと接触したとき
 * @param other 衝突イベントデータ
 */
void Actor::OnTriggerEnter(const Collision& other)
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->OnTriggerEnter(other);
    }
}

/**
 * @brief 他のトリガーコリジョンと接触中のとき
 */
void Actor::OnTriggerStay()
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->OnTriggerStay();
    }
}

/**
 * @brief 他のトリガーコリジョンと離れたとき
 * @param other 衝突イベントデータ
 */
void Actor::OnTriggerExit(const Collision& other)
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->OnTriggerExit(other);
    }
}

/**
 * @brief 他のコライダと接触したとき（2D）
 * @param other 衝突イベントデータ
 */
void Actor::OnCollisionEnter2D(const Collision2D& other)
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->OnCollisionEnter2D(other);
    }
}

/**
 * @brief 他のコライダと接触中のとき（2D）
 */
void Actor::OnCollisionStay2D()
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->OnCollisionStay2D();
    }
}

/**
 * @brief 他のコライダと離れたとき（2D）
 * @param other 衝突イベントデータ
 */
void Actor::OnCollisionExit2D(const Collision2D& other)
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->OnCollisionExit2D(other);
    }
}

/**
 * @brief 他のトリガーコリジョンと接触したとき（2D）
 * @param other 衝突イベントデータ
 */
void Actor::OnTriggerEnter2D(const Collision2D& other)
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->OnTriggerEnter2D(other);
    }
}

/**
 * @brief 他のトリガーコリジョンと接触中のとき（2D）
 */
void Actor::OnTriggerStay2D()
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->OnTriggerStay2D();
    }
}

/**
 * @brief 他のトリガーコリジョンと離れたとき（2D）
 * @param other 衝突イベントデータ
 */
void Actor::OnTriggerExit2D(const Collision2D& other)
{
    for (auto* comp : mComponents)
    {
        if (comp->GetActive())
            comp->OnTriggerExit2D(other);
    }
}

/**
 * @brief 指定したfrom→to方向を向くように回転
 * @param from 始点
 * @param to 終点
 * @param up 上方向
 */
void Actor::RotateToLookAt(const Vector3& from, const Vector3& to, const Vector3& up)
{
    if (!mRootComponent) return;
    mRootComponent->RotateToLookAt(from, to, up);
    mRecomputeWorldTransform = true;
}

/**
 * @brief 現在位置からtarget方向を向くように回転
 * @param target 注視点
 * @param up 上方向
 */
void Actor::LookAt(const Vector3& target, const Vector3& up)
{
    RotateToLookAt(GetPosition(), target, up);
}

