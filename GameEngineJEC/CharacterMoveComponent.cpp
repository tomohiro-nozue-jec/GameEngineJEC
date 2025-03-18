// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "ColliderComponent.h"
#include "CharacterMoveComponent.h"
#include "Actor.h"
#include "Game.h"
#include "PhysWorldEx.h"
#include "btBulletDynamicsCommon.h"
#include "BulletCollision\CollisionDispatch\btGhostObject.h"
#include "BulletDynamics\Character\btKinematicCharacterController.h"

CharacterMoveComponent::CharacterMoveComponent(Actor* owner, int updateOrder)
	:ColliderComponent(owner, updateOrder)
	, mpCharacterController(nullptr)
{
}

CharacterMoveComponent::~CharacterMoveComponent()
{
	if (mpCharacterController) {
		mOwner->GetGame()->GetPhysWorldEx()->RemoveAction(mpCharacterController);
		delete mpCharacterController;
		mpCharacterController = nullptr;
	}
}

void CharacterMoveComponent::InitCollisionObject(const Vector3& center, float radius, float height, float stepHeight, float slopeRadians)
{
	if (mpCharacterController)
	{
		SDL_Log("CharacterMoveComponent::InitCollisionObject: Already Initialized");
		exit(1);
	}
	mCenter = center;

	mpColShape = new btCapsuleShapeZ(radius, height);

	btTransform startTransform;
	startTransform.setIdentity();
	auto pos = mOwner->GetPosition() + mCenter;
	startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
	startTransform.setRotation(btQuaternion(mOwner->GetRotation().x, mOwner->GetRotation().y, mOwner->GetRotation().z, mOwner->GetRotation().w));

	mpGhostObject = new btPairCachingGhostObject;
	mpGhostObject->setUserPointer((void*)this);
	mpGhostObject->setCollisionShape(mpColShape);

	if (mIsTrigger)
		mpGhostObject->setCollisionFlags(mpGhostObject->getCollisionFlags() | btCollisionObject::CF_CHARACTER_OBJECT | btCollisionObject::CF_NO_CONTACT_RESPONSE);
	else
		mpGhostObject->setCollisionFlags(mpGhostObject->getCollisionFlags() | btCollisionObject::CF_CHARACTER_OBJECT);

	mpGhostObject->setWorldTransform(startTransform);

	mpCharacterController = new btKinematicCharacterController(mpGhostObject, (btConvexShape*)mpColShape, stepHeight, btVector3(0, 0, 1.0));
	mpCharacterController->setMaxSlope(slopeRadians);

	mOwner->GetGame()->GetPhysWorldEx()->AddCollisionObject(mpGhostObject, btBroadphaseProxy::CharacterFilter, btBroadphaseProxy::StaticFilter | btBroadphaseProxy::CharacterFilter | btBroadphaseProxy::DefaultFilter);
	mOwner->GetGame()->GetPhysWorldEx()->AddAction(mpCharacterController);
}

void CharacterMoveComponent::InitCollisionObject(const Vector3& center, const Vector3& size, float stepHeight, float slopeRadians)
{
	if (mpCharacterController)
	{
		SDL_Log("CharacterMoveComponent::InitCollisionObject: Already Initialized");
		exit(1);
	}
	mCenter = center;

	mpColShape = new btBoxShape(btVector3(btScalar(size.x * 0.5f), btScalar(size.y * 0.5f), btScalar(size.z * 0.5f)));

	btTransform startTransform;
	startTransform.setIdentity();
	auto pos = mOwner->GetPosition() + mCenter;
	startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
	startTransform.setRotation(btQuaternion(mOwner->GetRotation().x, mOwner->GetRotation().y, mOwner->GetRotation().z, mOwner->GetRotation().w));

	mpGhostObject = new btPairCachingGhostObject;
	mpGhostObject->setUserPointer((void*)this);
	mpGhostObject->setCollisionShape(mpColShape);

	if (mIsTrigger)
		mpGhostObject->setCollisionFlags(mpGhostObject->getCollisionFlags() | btCollisionObject::CF_CHARACTER_OBJECT | btCollisionObject::CF_NO_CONTACT_RESPONSE);
	else
		mpGhostObject->setCollisionFlags(mpGhostObject->getCollisionFlags() | btCollisionObject::CF_CHARACTER_OBJECT);

	mpGhostObject->setWorldTransform(startTransform);

	mpCharacterController = new btKinematicCharacterController(mpGhostObject, (btConvexShape*)mpColShape, stepHeight, btVector3(0, 0, 1.0));
	mpCharacterController->setMaxSlope(slopeRadians);

	mOwner->GetGame()->GetPhysWorldEx()->AddCollisionObject(mpGhostObject, btBroadphaseProxy::CharacterFilter, btBroadphaseProxy::StaticFilter | btBroadphaseProxy::CharacterFilter | btBroadphaseProxy::DefaultFilter);
	mOwner->GetGame()->GetPhysWorldEx()->AddAction(mpCharacterController);
}

void CharacterMoveComponent::Update(float deltaTime)
{
	btTransform trans = mpGhostObject->getWorldTransform();

	Vector3 pos;
	pos.x = float(trans.getOrigin().getX());
	pos.y = float(trans.getOrigin().getY());
	pos.z = float(trans.getOrigin().getZ());
	mOwner->SetPosition(pos - mCenter);

	auto _qt = trans.getRotation();
	Quaternion qt;
	qt.Set((float)_qt.getX(), (float)_qt.getY(), (float)_qt.getZ(), (float)_qt.getW());
	mOwner->SetRotation(qt);
}

void CharacterMoveComponent::SetWalkDirection(const Vector3& walkDirection)
{
	//計算は1/120秒ので、バイアス0.5をかける
	//Bullet側でどうにかする予定。CharacterControllerのバグ？
	mpCharacterController->setWalkDirection(btVector3(walkDirection.x * 0.5f, walkDirection.y * 0.5f, walkDirection.z*0.5f));
}

void CharacterMoveComponent::SetAngularVelocity(const Vector3& velocity)
{
	//SetWalkDirectionとちなって、こっちは大丈夫みたい。。。
	mpCharacterController->setAngularVelocity(btVector3(velocity.x, velocity.y, velocity.z));
}

void CharacterMoveComponent::SetFallSpeed(float fallSpeed)
{
	mpCharacterController->setFallSpeed(fallSpeed);
}
void CharacterMoveComponent::SetRestitution(float rest)
{
	mpCharacterController->getGhostObject()->setRestitution(rest);
}
void CharacterMoveComponent::SetGravity(const Vector3& gravity)
{
	mpCharacterController->setGravity(btVector3(gravity.x, gravity.y, gravity.z));
}

void CharacterMoveComponent::ReloadTranslate()
{
	btTransform startTransform;
	startTransform.setIdentity();
	auto pos = mOwner->GetPosition() + mCenter;
	startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
	startTransform.setRotation(btQuaternion(mOwner->GetRotation().x, mOwner->GetRotation().y, mOwner->GetRotation().z, mOwner->GetRotation().w));
	mpGhostObject->setWorldTransform(startTransform);
}

bool CharacterMoveComponent::OnGround() const
{
	return mpCharacterController->onGround();
}

void CharacterMoveComponent::ApplyImpulse(const Vector3& v)
{
	mpCharacterController->applyImpulse(btVector3(v.x, v.y, v.z));
}

const Vector3 CharacterMoveComponent::GetLinearVelocity() const
{
	btVector3 vec= mpCharacterController->getLinearVelocity();
	return Vector3((float)vec.getX(), (float)vec.getY(), (float)vec.getZ());
}
