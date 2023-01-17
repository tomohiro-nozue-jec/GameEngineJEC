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


ColliderComponent::ColliderComponent(Actor* owner, bool isTrigger)
	:Component(owner)
	, mpGhostObject(nullptr)
	, mIsTrigger(isTrigger)
	, mIsRigidBody(false)
	, mpColShape(nullptr)
{
	mOwner->GetGame()->GetPhysWorldEx()->AddColliderComponent(this);
	mOwner->GetGame()->GetPhysWorldEx()->AddAction(this);
	mCount.clear();
}

ColliderComponent::~ColliderComponent()
{
	if (mpGhostObject) {
		mOwner->GetGame()->GetPhysWorldEx()->RemoveAction(this);
		mOwner->GetGame()->GetPhysWorldEx()->RemoveCollisionObject(mpGhostObject);
		delete mpGhostObject;
	}

	if (mpColShape) delete mpColShape;

	mOwner->GetGame()->GetPhysWorldEx()->RemoveColliderComponent(this);
	mCount.clear();
}

void ColliderComponent::updateAction(btCollisionWorld* collisionWorld, btScalar deltaTime)
{
}

void ColliderComponent::Update(float deltaTime)
{
	// Base class update moves based on forward speed
#if 0
	if (mpGhostObject) {
#else
	if (!mIsRigidBody) {
#endif
		btTransform startTransform;
		startTransform.setIdentity();
		auto pos = mOwner->GetPosition() + mCenter;
		startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
		startTransform.setRotation(btQuaternion(mOwner->GetRotation().x, mOwner->GetRotation().y, mOwner->GetRotation().z, mOwner->GetRotation().w));
		mpGhostObject->setWorldTransform(startTransform);
	}

	mIsStayEx.clear();
}

void ColliderComponent::SetFriction(float f)
{
	if (mpGhostObject) mpGhostObject->setFriction(f);
}

float ColliderComponent::GetFriction()
{
	if (mpGhostObject) return (float)mpGhostObject->getFriction();
	else return 0.5;
}

void ColliderComponent::SetRestitution(float f)
{
	if (mpGhostObject) mpGhostObject->setRestitution(f);

}

float ColliderComponent::GetRestitution()
{
	if (mpGhostObject) return float(mpGhostObject->getRestitution());
	else return 0.f;
}


void ColliderComponent::InitCollisionObject(const Vector3& center)
{
}

void ColliderComponent::InitCollisionObject(const Vector3& center, const Vector3& size)
{
}

void ColliderComponent::InitCollisionObject(const Vector3& center, const Vector2& size)
{
}

void ColliderComponent::InitCollisionObject(const Vector3& center, float radius)
{
}

void ColliderComponent::InitCollisionObject(const Vector3& center, float radius, float height)
{
}

void ColliderComponent::InitCollisionObject(const Vector3& center, float radius, float height, float stepHeight, float slopeRadians)
{
}

void ColliderComponent::InitCollisionObject(const Vector3& center, const Vector3& normal, float constant)
{
}
