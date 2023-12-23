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
	:Component(owner, updateOrder)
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
	}

	if (mpColShape) delete mpColShape;

	mOwner->GetGame()->GetPhysWorldEx()->RemoveColliderComponent(this);
	mCount.clear();
}

void ColliderComponent::RemoveGhostObject()
{
	delete mpGhostObject;
	mpGhostObject = nullptr;
}

void ColliderComponent::updateAction(btCollisionWorld* collisionWorld, btScalar deltaTime)
{
}

void ColliderComponent::Update(float deltaTime)
{
	// Base class update moves based on forward speed
	if (!mIsRigidBody) {
		btTransform startTransform;
		startTransform.setIdentity();
		auto pos = mOwner->GetPosition() + mCenter;
		startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
		startTransform.setRotation(btQuaternion(mOwner->GetRotation().x, mOwner->GetRotation().y, mOwner->GetRotation().z, mOwner->GetRotation().w));

		auto parent= mOwner->GetRootComponent()->GetParent();
		if(parent)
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
