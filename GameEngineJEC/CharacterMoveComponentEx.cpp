// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "ColliderComponent.h"
#include "CharacterMoveComponentEx.h"
#include "Actor.h"
#include "Game.h"
#include "PhysWorldEx.h"
#include "btBulletDynamicsCommon.h"
#include "BulletCollision\CollisionDispatch\btGhostObject.h"
#include "BulletDynamics\Character\btKinematicCharacterController.h"

CharacterMoveComponentEx::CharacterMoveComponentEx(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
	, mpCharacterController(nullptr)
	, mStepHeight(0.5)
	, mSlopeRadians(Math::ToRadians(45.0))
{
}

CharacterMoveComponentEx::~CharacterMoveComponentEx()
{
	if (mpCharacterController) {
		mOwner->GetGame()->GetPhysWorldEx()->RemoveAction(mpCharacterController);
		delete mpCharacterController;
	}

}

void CharacterMoveComponentEx::InitCollisionObject(float stepHeight, float slopeRadians)
{
	mpColliderComponent = this->GetOwner()->GetComponent<ColliderComponent>();
	if (mpColliderComponent) {
		auto pGhostObject = mpColliderComponent->GetGhostObject();
		auto pColShape = mpColliderComponent->GetCollisionShape();

		mOwner->GetGame()->GetPhysWorldEx()->RemoveAction(mpColliderComponent);
		mOwner->GetGame()->GetPhysWorldEx()->RemoveCollisionObject(pGhostObject);
		mpColliderComponent->SetIsRigidBody(true);

		pGhostObject->setCollisionFlags(pGhostObject->getCollisionFlags() | btCollisionObject::CF_CHARACTER_OBJECT);
		mpCharacterController = new btKinematicCharacterController(pGhostObject, (btConvexShape*)pColShape, stepHeight, btVector3(0, 0, 1.0));
		mpCharacterController->setMaxSlope(slopeRadians);

		mOwner->GetGame()->GetPhysWorldEx()->AddCollisionObject(pGhostObject, btBroadphaseProxy::CharacterFilter, btBroadphaseProxy::StaticFilter | btBroadphaseProxy::CharacterFilter | btBroadphaseProxy::DefaultFilter);
		mOwner->GetGame()->GetPhysWorldEx()->AddAction(mpCharacterController);
	}
	else
	{
		SDL_Log("CharacterMoveComponentEx requires ColliderComponent.");
		exit(1);
	}
}


void CharacterMoveComponentEx::Start()
{
	mpColliderComponent = this->GetOwner()->GetComponent<ColliderComponent>();
	if (mpColliderComponent) {
		auto pGhostObject = mpColliderComponent->GetGhostObject();
		auto pColShape = mpColliderComponent->GetCollisionShape();

		mOwner->GetGame()->GetPhysWorldEx()->RemoveAction(mpColliderComponent);
		mOwner->GetGame()->GetPhysWorldEx()->RemoveCollisionObject(pGhostObject);
		mpColliderComponent->SetIsRigidBody(true);

		pGhostObject->setCollisionFlags(pGhostObject->getCollisionFlags() | btCollisionObject::CF_CHARACTER_OBJECT);
		mpCharacterController = new btKinematicCharacterController(pGhostObject, (btConvexShape*)pColShape, mStepHeight, btVector3(0, 0, 1.0));
		mpCharacterController->setMaxSlope(mSlopeRadians);

		mOwner->GetGame()->GetPhysWorldEx()->AddCollisionObject(pGhostObject, btBroadphaseProxy::CharacterFilter, btBroadphaseProxy::StaticFilter | btBroadphaseProxy::CharacterFilter | btBroadphaseProxy::DefaultFilter);
		mOwner->GetGame()->GetPhysWorldEx()->AddAction(mpCharacterController);
	}
	else
	{
		SDL_Log("CharacterMoveComponentEx requires ColliderComponent.");
		exit(1);
	}
}

void CharacterMoveComponentEx::Update(float deltaTime)
{
	btTransform trans = mpColliderComponent->GetGhostObject()->getWorldTransform();

	Vector3 pos;
	pos.x = float(trans.getOrigin().getX());
	pos.y = float(trans.getOrigin().getY());
	pos.z = float(trans.getOrigin().getZ());
	mOwner->SetPosition(pos - mpColliderComponent->GetCenter());

	auto _qt = trans.getRotation();
	Quaternion qt;
	qt.Set((float)_qt.getX(), (float)_qt.getY(), (float)_qt.getZ(), (float)_qt.getW());
	mOwner->SetRotation(qt);
}

void CharacterMoveComponentEx::SetWalkDirection(const Vector3& walkDirection)
{
	//計算は1/120秒ので、バイアス0.5をかける
	//Bullet側でどうにかする予定。CharacterControllerのバグ？
	mpCharacterController->setWalkDirection(btVector3(walkDirection.x * 0.5f, walkDirection.y * 0.5f, walkDirection.z*0.5f));
}

void CharacterMoveComponentEx::SetAngularVelocity(const Vector3& velocity)
{
	//SetWalkDirectionとちなって、こっちは大丈夫みたい。。。
	mpCharacterController->setAngularVelocity(btVector3(velocity.x, velocity.y, velocity.z));
}

void CharacterMoveComponentEx::SetFallSpeed(float fallSpeed)
{
	mpCharacterController->setFallSpeed(fallSpeed);
}
void CharacterMoveComponentEx::SetRestitution(float rest)
{
	mpCharacterController->getGhostObject()->setRestitution(rest);
}
void CharacterMoveComponentEx::SetGravity(const Vector3& gravity)
{
	mpCharacterController->setGravity(btVector3(gravity.x, gravity.y, gravity.z));
}

void CharacterMoveComponentEx::ReloadTranslate()
{
	btTransform startTransform;
	startTransform.setIdentity();
	auto pos = mOwner->GetPosition() + mpColliderComponent->GetCenter();
	startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
	startTransform.setRotation(btQuaternion(mOwner->GetRotation().x, mOwner->GetRotation().y, mOwner->GetRotation().z, mOwner->GetRotation().w));
	mpColliderComponent->GetGhostObject()->setWorldTransform(startTransform);
}

bool CharacterMoveComponentEx::OnGround() const
{
	return mpCharacterController->onGround();
}

void CharacterMoveComponentEx::ApplyImpulse(const Vector3& v)
{
	mpCharacterController->applyImpulse(btVector3(v.x, v.y, v.z));
}

const Vector3 CharacterMoveComponentEx::GetLinearVelocity() const
{
	btVector3 vec= mpCharacterController->getLinearVelocity();
	return Vector3((float)vec.getX(), (float)vec.getY(), (float)vec.getZ());
}
