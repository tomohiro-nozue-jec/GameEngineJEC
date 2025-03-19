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


ColliderComponent::ColliderComponent(Actor* owner, int updateOrder)
	:SceneComponent(owner, updateOrder)
	, mpGhostObject(nullptr)
	, mIsTrigger(false)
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
		mpGhostObject = nullptr;
	}

	if (mpColShape) {
		delete mpColShape;
		mpColShape = nullptr;
	}

	mOwner->GetGame()->GetPhysWorldEx()->RemoveColliderComponent(this);
	mCount.clear();
}

void ColliderComponent::updateAction(btCollisionWorld* collisionWorld, btScalar deltaTime)
{
}

void ColliderComponent::Update(float deltaTime)
{
	// Base class update moves based on forward speed
	if (!mIsRigidBody) {
#if 0
		btTransform startTransform;
		startTransform.setIdentity();
		auto pos = GetPosition() + mCenter;
		startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
		startTransform.setRotation(btQuaternion(GetRotation().x, GetRotation().y, GetRotation().z, GetRotation().w));

		auto parent= mOwner->GetRootComponent()->GetParent();
		if(parent && parent != this)
		{
			auto parentWorldTransform = parent->GetWorldTransform();
			auto parentPos = parentWorldTransform.GetTranslation();

			btTransform startParentTransform;
			startParentTransform.setIdentity();

			btMatrix3x3 btMat33;
			btMat33.setIdentity();
			for (int i = 0; i < 3; i++) {
				for (int j = 0; j < 3; j++) {
					btMat33[i][j] = parentWorldTransform.mat[j][i];
				}
			}
			startParentTransform.setBasis(btMat33);
			startParentTransform.setOrigin(btVector3(parentPos.x, parentPos.y, parentPos.z));

			startTransform = startParentTransform * startTransform;
		}
#else
		btTransform startTransform;
		startTransform.setIdentity();
		auto pos = GetPosition() + mCenter;
		startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
		startTransform.setRotation(btQuaternion(GetRotation().x, GetRotation().y, GetRotation().z, GetRotation().w));

		auto parent = mOwner->GetRootComponent()->GetParent();
		if (parent && parent != this)
		{

			auto parentPos = parent->GetPosition();
			auto parentRot = parent->GetRotation();

			btTransform startParentTransform;
			startParentTransform.setIdentity();
			startParentTransform.setOrigin(btVector3(parentPos.x, parentPos.y, parentPos.z));
			startParentTransform.setRotation(btQuaternion(parentRot.x, parentRot.y, parentRot.z, parentRot.w));

			startTransform = startParentTransform * startTransform;
		}

#endif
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
