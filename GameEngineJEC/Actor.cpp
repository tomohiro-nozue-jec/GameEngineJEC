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
    // forwardが無効なら何もしない
    if (Math::NearZero(forward.LengthSq()))
    {
        return;
    }

    Vector3 fwd = forward;
    fwd.Normalize();

    // ---- 1) まずは従来どおり「+X -> forward」の回転を作る ----
    Quaternion baseRot;
    float dot = Vector3::Dot(Vector3::UnitX, fwd);
    dot = Math::Clamp(dot, -1.0f, 1.0f);

    if (dot > 0.9999f)
    {
        baseRot = Quaternion::Identity;
    }
    else if (dot < -0.9999f)
    {
        baseRot = Quaternion(Vector3::UnitZ, Math::Pi);
    }
    else
    {
        Vector3 axis = Vector3::Cross(Vector3::UnitX, fwd);
        axis.Normalize();
        baseRot = Quaternion(axis, Math::Acos(dot));
    }

    // up無効なら従来挙動で終了
    if (Math::NearZero(up.LengthSq()))
    {
        SetRotation(baseRot);
        return;
    }

    // ---- 2) upを満たすように、forward軸まわりのtwistだけ追加 ----
    Vector3 desiredUp = up;
    desiredUp.Normalize();

    // forward成分を除去して平面上に射影
    desiredUp -= fwd * Vector3::Dot(desiredUp, fwd);
    if (Math::NearZero(desiredUp.LengthSq()))
    {
        SetRotation(baseRot);
        return;
    }
    desiredUp.Normalize();

    // baseRot適用後の現在up
    Vector3 currentUp = Vector3::Transform(Vector3::UnitZ, baseRot);
    currentUp -= fwd * Vector3::Dot(currentUp, fwd);
    if (Math::NearZero(currentUp.LengthSq()))
    {
        SetRotation(baseRot);
        return;
    }
    currentUp.Normalize();

    float cosTheta = Vector3::Dot(currentUp, desiredUp);
    cosTheta = Math::Clamp(cosTheta, -1.0f, 1.0f);

    // 微小角はtwist省略（揺れ防止）
    if (cosTheta > 0.9999f)
    {
        SetRotation(baseRot);
        return;
    }

    float angle = Math::Acos(cosTheta);

    // ねじり方向の符号
    float sign = Vector3::Dot(Vector3::Cross(currentUp, desiredUp), fwd) < 0.0f ? -1.0f : 1.0f;
    Quaternion twist(fwd, angle * sign);

    // base回転の後にtwistを適用
    Quaternion finalRot = Quaternion::Concatenate(baseRot, twist);
    finalRot.Normalize();

    SetRotation(finalRot);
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

