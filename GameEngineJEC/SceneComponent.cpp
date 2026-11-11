// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "SceneComponent.h"
#include "Actor.h"
#include "Game.h"

/**
 * @brief コンストラクタ
 * @param owner 所有するアクター
 * @param updateOrder 更新順序
 * @param parent 親コンポーネント
 */
SceneComponent::SceneComponent(Actor* owner, int updateOrder, SceneComponent* parent)
    : Component(owner, updateOrder)
    , mParent(nullptr)
    , mChilds()
    , mRecomputeWorldTransform(true)
    , mWorldTransform()
    , mPosition(Vector3::Zero)
    , mRotation(Quaternion::Identity)
    , mScale(Vector3(1.0f, 1.0f, 1.0f))
{
    if (parent) {
        mParent = parent;
        mParent->AddChild(this);
    }
    else if (mOwner->GetRootComponent()) {
        mParent = mOwner->GetRootComponent();
        mParent->AddChild(this);
    }
}

/**
 * @brief デストラクタ
 */
SceneComponent::~SceneComponent() = default;

/**
 * @brief ワールド変換行列を計算する
 * @param force 強制的に再計算するか
 */
void SceneComponent::ComputeWorldTransform(bool force)
{
    if (mRecomputeWorldTransform || force)
    {
        mRecomputeWorldTransform = false;

        // スケール→回転→平行移動の順でローカル変換行列を作成
        Matrix4 localTransform = Matrix4::CreateScale(mScale);
        localTransform *= Matrix4::CreateFromQuaternion(mRotation);
        localTransform *= Matrix4::CreateTranslation(mPosition);

        if (mParent != nullptr)
            mWorldTransform = localTransform * mParent->GetWorldTransform();
        else
            mWorldTransform = localTransform;

        //CharacterMoveComponent::InitCollisionObjectの中で物理の計算結果を
        //再度ルートコンポーネントにもどしてるので
        //ActorのコンストラクターでCharacterMoveComponent::InitCollisionObject()をする場合は
        //再度、ReloadTranslateでルートコンポーネント(移動、回転、拡縮）を更新するほうがよい
        //なぜなら、アクター生成後にすぐに移動、回転、拡縮を修正しても、前述のとおり
        //物理の計算で上書きされて無効になるから
        auto cc = dynamic_cast<ColliderComponent*>(this);
        if (cc)
        {
            cc->ReloadTranslate();
        }

        // 親が変更されたら、子のマトリックスも強制的に再計算
        for (auto* child : mChilds)
        {
            child->ComputeWorldTransform(true);
        }
    }
}

/**
 * @brief スケールを設定
 * @param scale スケール値
 */
void SceneComponent::SetScale(Vector3 scale)
{
    mScale = scale;
    mRecomputeWorldTransform = true;
}

/**
 * @brief 位置を設定
 * @param pos 位置ベクトル
 */
void SceneComponent::SetPosition(Vector3 pos)
{
    mPosition = pos;
    mRecomputeWorldTransform = true;
}

/**
 * @brief 回転を設定
 * @param qt クォータニオン
 */
void SceneComponent::SetRotation(Quaternion qt)
{
    mRotation = qt;
    mRecomputeWorldTransform = true;
}

/**
 * @brief ワールド変換行列を取得
 * @return ワールド変換行列
 */
const Matrix4& SceneComponent::GetWorldTransform() const
{
    return mWorldTransform;
}

/**
 * @brief スケールを取得
 * @return スケール値
 */
const Vector3& SceneComponent::GetScale() const
{
    return mScale;
}

/**
 * @brief 位置を取得
 * @return 位置ベクトル
 */
const Vector3& SceneComponent::GetPosition() const
{
    return mPosition;
}

/**
 * @brief 回転を取得
 * @return クォータニオン
 */
const Quaternion& SceneComponent::GetRotation() const
{
    return mRotation;
}

/**
 * @brief 親コンポーネントを設定
 * @param parent 親コンポーネント
 */
void SceneComponent::SetParent(SceneComponent* parent)
{
    if (parent) {
        mParent = parent;
        mParent->AddChild(this);
    }
    else if (mOwner->GetRootComponent()) {
        mParent = mOwner->GetRootComponent();
        mParent->AddChild(this);
    }
}

/**
 * @brief 親コンポーネントをnullptrに設定
 */
void SceneComponent::SetParentNull()
{
    mParent = nullptr;
}

/**
 * @brief 親コンポーネントを取得
 * @return 親コンポーネント
 */
SceneComponent* SceneComponent::GetParent()
{
    return mParent;
}

/**
 * @brief 親コンポーネントをクリア
 */
void SceneComponent::ClearParent()
{
    if (mParent)
    {
        mParent->DeleteChild(this);
        mParent = nullptr;
    }
}

/**
 * @brief 子コンポーネントを追加
 * @param child 追加する子
 */
void SceneComponent::AddChild(SceneComponent* child)
{
    mChilds.emplace_back(child);
}

/**
 * @brief 子コンポーネントを削除
 * @param child 削除する子
 */
void SceneComponent::DeleteChild(SceneComponent* child)
{
    auto iter = std::find(mChilds.begin(), mChilds.end(), child);
    if (iter != mChilds.end())
    {
        std::iter_swap(iter, mChilds.end() - 1);
        mChilds.pop_back();
    }
}

/**
 * @brief 全ての子コンポーネントをクリア
 */
void SceneComponent::ClearChilds()
{
    for (auto* child : mChilds)
    {
        // Actorの親子関係だけ切り離す
        // ※自身にぶら下がっている（つまり同じActorを親とする）Sceneコンポーネントは
        // そのままにしておく。Deleteでよばれるので
        if (child->GetOwner()->GetRootComponent() != this)
            child->SetParent(nullptr);
    }
    mChilds.clear();
}

/**
 * @brief 子コンポーネント一覧を取得
 * @return 子コンポーネントの配列
 */
std::vector<SceneComponent*> SceneComponent::GetChilds() const
{
    return mChilds;
}

/**
 * @brief 指定方向に回転
 * @param forward 向きたい方向
 * @param up 上方向
 */
void SceneComponent::RotateToNewForward(const Vector3& forward, const Vector3& up)
{
    SetRotation(Quaternion::CreateFromForwardUp(forward, up, Vector3::UnitX));
}

void SceneComponent::RotateToLookAt(const Vector3& from, const Vector3& to, const Vector3& up)
{
    const Vector3 forward = to - from;
    RotateToNewForward(forward, up);
}

void SceneComponent::LookAt(const Vector3& target, const Vector3& up)
{
    RotateToLookAt(GetPosition(), target, up);
}
