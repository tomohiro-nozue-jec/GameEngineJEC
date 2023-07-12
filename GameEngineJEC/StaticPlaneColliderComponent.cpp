// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "ColliderComponent.h"
#include "StaticPlaneColliderComponent.h"
#include "Actor.h"
#include "Game.h"
#include "PhysWorldEx.h"
#include "btBulletDynamicsCommon.h"
#include "BulletCollision\CollisionDispatch\btGhostObject.h"

StaticPlaneColliderComponent::StaticPlaneColliderComponent(Actor* owner, int updateOrder)
	:ColliderComponent(owner, updateOrder)
{
}

StaticPlaneColliderComponent::~StaticPlaneColliderComponent()
{
}


void StaticPlaneColliderComponent::InitCollisionObject(const Vector3& center, const Vector3& normal, float constant)
{
	mCenter = center;

	mpColShape = new btStaticPlaneShape(btVector3(normal.x, normal.y, normal.z), constant);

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
