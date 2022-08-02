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
#include "Bullet\btBulletDynamicsCommon.h"
#include "Bullet\BulletCollision\CollisionDispatch\btGhostObject.h"


ColliderComponent::ColliderComponent(Actor* owner, bool isTrigger)
	:Component(owner)
	,mpGhostObject(nullptr)
	,mIsTrigger(isTrigger)
	,mpColShape(nullptr)
{
	mOwner->GetGame()->GetPhysWorldEx()->AddColliderComponent(this);
	mCount.clear();
}

ColliderComponent::~ColliderComponent()
{
	if (mpGhostObject) {
		mOwner->GetGame()->GetPhysWorldEx()->RemoveCollisionObject(mpGhostObject);
		delete mpGhostObject;
	}

	if(mpColShape) delete mpColShape;

	mOwner->GetGame()->GetPhysWorldEx()->RemoveColliderComponent(this);
	mCount.clear();
}

void ColliderComponent::Update(float deltaTime)
{
	// Base class update moves based on forward speed
	if (mpGhostObject) {
		btTransform trans = mpGhostObject->getWorldTransform();

		Vector3 pos;
		pos.x = float(trans.getOrigin().getX());
		pos.y = float(trans.getOrigin().getY());
		pos.z = float(trans.getOrigin().getZ());
		mOwner->SetPosition(pos-mCenter);

		auto _qt= trans.getRotation();
		Quaternion qt;
		qt.Set( (float)_qt.getX(), (float)_qt.getY(), (float)_qt.getZ(), (float)_qt.getW());
		mOwner->SetRotation(qt);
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


void ColliderComponent::SetCollisionObject(Vector3 center)
{
}

void ColliderComponent::SetCollisionObject(Vector3 center, Vector3 size)
{
}

void ColliderComponent::SetCollisionObject(Vector3 center, Vector2 size)
{
}

void ColliderComponent::SetCollisionObject(Vector3 center, float radius)
{
}

void ColliderComponent::SetCollisionObject(Vector3 center, float radius, float height)
{
}

void ColliderComponent::SetCollisionObject(Vector3 center, float radius, float height, float stepHeight, float slopeRadians)
{
}

void ColliderComponent::SetCollisionObject(Vector3 center, Vector3 normal, float constant)
{
}
