// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "ColliderComponent.h"
#include "BoxColliderComponent.h"
#include "Actor.h"
#include "Game.h"
#include "PhysWorldEx.h"
#include "btBulletDynamicsCommon.h"
#include "BulletCollision\CollisionDispatch\btGhostObject.h"

/**
 * @brief ボックスコライダーコンポーネントのコンストラクタ
 */
BoxColliderComponent::BoxColliderComponent(Actor* owner, int updateOrder)
    : ColliderComponent(owner, updateOrder)
{
}

/**
 * @brief デストラクタ
 */
BoxColliderComponent::~BoxColliderComponent()
{
}

/**
 * @brief 衝突オブジェクト初期化
 */
void BoxColliderComponent::InitCollisionObject(const Vector3& center, float x, float y, float z)
{
    mCenter = center;

    mpColShape = new btBoxShape(btVector3(btScalar(x * 0.5f), btScalar(y * 0.5f), btScalar(z * 0.5f)));

    btTransform startTransform;
    startTransform.setIdentity();
    auto pos = mOwner->GetPosition() + mCenter;
    startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
    startTransform.setRotation(btQuaternion(mOwner->GetRotation().x, mOwner->GetRotation().y, mOwner->GetRotation().z, mOwner->GetRotation().w));

    mpGhostObject = new btPairCachingGhostObject;
    mpGhostObject->setUserPointer((void*)this);
    mpGhostObject->setCollisionShape(mpColShape);

    if (mIsTrigger)
        mpGhostObject->setCollisionFlags(mpGhostObject->getCollisionFlags() | btCollisionObject::CF_NO_CONTACT_RESPONSE);
    else
        mpGhostObject->setCollisionFlags(mpGhostObject->getCollisionFlags());

    mpGhostObject->setWorldTransform(startTransform);

    mOwner->GetGame()->GetPhysWorldEx()->AddCollisionObject(mpGhostObject);
}

