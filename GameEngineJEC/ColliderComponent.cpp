// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "ColliderComponent.h"
#include "Actor.h"
#include "Game.h"
#include "PhysWorldEx.h"
#include "btBulletDynamicsCommon.h"
#include "BulletCollision\CollisionDispatch\btGhostObject.h"

/**
 * @brief 3Dコライダーコンポーネントのコンストラクタ
 */
ColliderComponent::ColliderComponent(Actor* owner, int updateOrder)
    : SceneComponent(owner, updateOrder)
    , mpGhostObject(nullptr)
    , mIsTrigger(false)
    , mIsRigidBody(false)
    , mpColShape(nullptr)
{
    mOwner->GetGame()->GetPhysWorldEx()->AddColliderComponent(this);
    mOwner->GetGame()->GetPhysWorldEx()->AddAction(this);
    mCount.clear();
}

/**
 * @brief デストラクタ
 */
ColliderComponent::~ColliderComponent()
{
    if (mpGhostObject) {
        mOwner->GetGame()->GetPhysWorldEx()->RemoveAction(this);
        mOwner->GetGame()->GetPhysWorldEx()->RemoveCollisionObject(mpGhostObject);
        delete mpGhostObject;
        mpGhostObject = nullptr;
    }

    if (mpColShape) {
        delete mpColShape;
        mpColShape = nullptr;
    }

    mOwner->GetGame()->GetPhysWorldEx()->RemoveColliderComponent(this);
    mCount.clear();
}

/**
 * @brief 初期化処理
 */
void ColliderComponent::Start()
{
    if (!mpColShape)
        SDL_assert(false && "ColliderComponent::Start() mpColShape is null.Be sure to call the InitCollisionObject() before calling the Start().");

    if (!mpGhostObject)
        SDL_assert(false && "ColliderComponent::Start() mpGhostObject is null.Be sure to call the InitCollisionObject() before calling the Start().");
}

/**
 * @brief Bullet物理アクション更新
 */
void ColliderComponent::updateAction(btCollisionWorld* collisionWorld, btScalar deltaTime)
{
}

/**
 * @brief 位置再計算
 */
void ColliderComponent::ReloadTranslate()
{
    btTransform startTransform;
    startTransform.setIdentity();
    auto pos = mOwner->GetPosition() + GetCenter();
    startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
    startTransform.setRotation(btQuaternion(mOwner->GetRotation().x, mOwner->GetRotation().y, mOwner->GetRotation().z, mOwner->GetRotation().w));
    GetGhostObject()->setWorldTransform(startTransform);
}

/**
 * @brief 更新処理
 */
void ColliderComponent::Update(float deltaTime)
{
    if (!mIsRigidBody) {
        btTransform startTransform;
        startTransform.setIdentity();
        auto pos = GetPosition() + mCenter;
        startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
        startTransform.setRotation(btQuaternion(GetRotation().x, GetRotation().y, GetRotation().z, GetRotation().w));

        auto parent = mOwner->GetRootComponent()->GetParent();
        if (parent)
        {
#if 0
            auto parentPos = parent->GetPosition();
            auto parentRot = parent->GetRotation(); 
#else
            auto parentWorld = parent->GetWorldTransform();
            auto parentPos = parent->GetWorldTransform().GetTranslation();
            auto parentRot = Quaternion::GetRotation(parentWorld);
#endif

            btTransform startParentTransform;
            startParentTransform.setIdentity();
            startParentTransform.setOrigin(btVector3(parentPos.x, parentPos.y, parentPos.z));
            startParentTransform.setRotation(btQuaternion(parentRot.x, parentRot.y, parentRot.z, parentRot.w));

            startTransform = startParentTransform * startTransform;
        }

        mpGhostObject->setWorldTransform(startTransform);
    }

    mIsStayEx.clear();
}

/**
 * @brief 摩擦係数設定
 */
void ColliderComponent::SetFriction(float f)
{
    if (mpGhostObject) mpGhostObject->setFriction(f);
}

/**
 * @brief 摩擦係数取得
 */
float ColliderComponent::GetFriction()
{
    if (mpGhostObject) return (float)mpGhostObject->getFriction();
    else return 0.5f;
}

/**
 * @brief 反発係数設定
 */
void ColliderComponent::SetRestitution(float f)
{
    if (mpGhostObject) mpGhostObject->setRestitution(f);
}

/**
 * @brief 反発係数取得
 */
float ColliderComponent::GetRestitution()
{
    if (mpGhostObject) return float(mpGhostObject->getRestitution());
    else return 0.f;
}
