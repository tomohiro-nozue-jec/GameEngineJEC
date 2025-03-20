// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------


#include "RigidBodyComponent.h"
#include "ColliderComponent.h"
#include "Actor.h"
#include "Game.h"
#include "PhysWorldEx.h"
#pragma warning(disable : 4099)
#include "BulletDynamics\Dynamics\btActionInterface.h"
#include "btBulletDynamicsCommon.h"
#include "BulletCollision\CollisionDispatch\btGhostObject.h"
#include "BulletDynamics\Character\btKinematicCharacterController.h"
#pragma warning(default : 4099)

RigidBodyComponent::RigidBodyComponent(Actor* owner, int updateOrder)
	:Component(owner)
	, mpMyMotionState(nullptr)
	, mpRigitBody(nullptr)
	, mCenter(Vector3::Zero)
	, mLinearFactor(Vector3(1.f, 1.f, 1.f))
	, mAngularFactor(Vector3(1.f, 1.f, 1.f))
	, mGravity(Vector3(0, 0, -9.8f * 100.f))
	, mForce(Vector3::Zero)
	, mForcePos(Vector3::Zero)
	, mMass(10.f)
	, mLinearVelocity(Vector3::Zero)
{
	mOwner->GetGame()->GetPhysWorldEx()->AddRigitBodyComponent(this);
	mOwner->GetGame()->GetPhysWorldEx()->AddAction(this);
}

RigidBodyComponent::~RigidBodyComponent()
{
	if (mpRigitBody) {
		mOwner->GetGame()->GetPhysWorldEx()->RemoveAction(this);
		mOwner->GetGame()->GetPhysWorldEx()->RemoveRigitBody(mpRigitBody);
		delete mpRigitBody;
	}
	if (mpMyMotionState) {
		delete mpMyMotionState;
	}

	mOwner->GetGame()->GetPhysWorldEx()->RemoveRigitBodyComponent(this);
}

void RigidBodyComponent::updateAction(btCollisionWorld* collisionWorld, btScalar deltaTime)
{
}

void RigidBodyComponent::Start()
{
	btCollisionShape* colShape = nullptr;
	auto cc = this->GetOwner()->GetComponent<ColliderComponent>();
	if (cc) {
		colShape = cc->GetCollisionShape();
		mCenter = cc->GetCenter();
		mOwner->GetGame()->GetPhysWorldEx()->RemoveAction(cc);
		mOwner->GetGame()->GetPhysWorldEx()->RemoveCollisionObject(cc->GetGhostObject());
		cc->SetIsRigidBody(true);

		/// Create Dynamic Objects
		btTransform startTransform;
		startTransform.setIdentity();
		auto pos = cc->GetPosition() + mCenter;
		startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
		startTransform.setRotation(btQuaternion(cc->GetRotation().x, cc->GetRotation().y, cc->GetRotation().z, cc->GetRotation().w));

		auto parent = cc->GetParent();
		if (parent) {
			auto parentPos = parent->GetPosition();
			auto parentRot = parent->GetRotation();

			btTransform startParentTransform;
			startParentTransform.setIdentity();
			startParentTransform.setOrigin(btVector3(parentPos.x, parentPos.y, parentPos.z));
			startParentTransform.setRotation(btQuaternion(parentRot.x, parentRot.y, parentRot.z, parentRot.w));

			startTransform = startParentTransform * startTransform;
		}

		btScalar mass(mMass);

		//rigidbody is dynamic if and only if mass is non zero, otherwise static
		bool isDynamic = (mass > 0.00001f);

		btVector3 localInertia(0, 0, 0);
		if (isDynamic && colShape)
			colShape->calculateLocalInertia(mass, localInertia);

		//using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
		mpMyMotionState = new btDefaultMotionState(startTransform);
		btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, mpMyMotionState, colShape, localInertia);
		mpRigitBody = new btRigidBody(rbInfo);
		mpRigitBody->setUserPointer((void*)cc);
		mpRigitBody->setFriction(cc->GetFriction());
		mpRigitBody->setRestitution(cc->GetRestitution());

		mOwner->GetGame()->GetPhysWorldEx()->AddRigitBody(mpRigitBody);

		SetLinearFactor(mLinearFactor);
		SetAngularFactor(mAngularFactor);
		SetLinearVelocity(mLinearVelocity);
		ApplyForce(mForce, mForcePos);
		SetGravity(mGravity);
	}
}

void RigidBodyComponent::Update(float deltaTime)
{
	// Base class update moves based on forward speed
	if (mpRigitBody) {
		btTransform trans = mpRigitBody->getWorldTransform();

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
}

btRigidBody* RigidBodyComponent::GetRigitBody() {
	return mpRigitBody;
}

void RigidBodyComponent::SetLinearFactor(const Vector3& vec)
{
	mLinearFactor = vec;
	if (mpRigitBody) {
		mpRigitBody->activate(true);
		mpRigitBody->setLinearFactor(btVector3(vec.x, vec.y, vec.z));
	}
}

void RigidBodyComponent::SetAngularFactor(const Vector3& vec)
{
	mAngularFactor = vec;
	if (mpRigitBody) {
		mpRigitBody->activate(true);
		mpRigitBody->setAngularFactor(btVector3(vec.x, vec.y, vec.z));
	}
}

void RigidBodyComponent::SetGravity(const Vector3& vec)
{
	mGravity = vec;
	if (mpRigitBody) {
		mpRigitBody->activate(true);
		mpRigitBody->setGravity(btVector3(vec.x, vec.y, vec.z));
	}
}

void RigidBodyComponent::ApplyForce(const Vector3& force, const Vector3& pos)
{
	mForce = force;
	mForcePos = pos;
	if (mpRigitBody) {
		mpRigitBody->activate(true);
		mpRigitBody->applyForce(btVector3(force.x, force.y, force.z), btVector3(pos.x, pos.y, pos.z));
	}
}

void RigidBodyComponent::ApplyCentralImpulse(const Vector3& force)
{
	mForce = force;
	if (mpRigitBody) {
		mpRigitBody->activate(true);
		mpRigitBody->applyCentralImpulse(btVector3(force.x, force.y, force.z));
	}
}

void RigidBodyComponent::SetLinearVelocity(const Vector3& vec)
{
	mLinearVelocity = vec;
	if (mpRigitBody) {
		mpRigitBody->activate(true);
		mpRigitBody->setLinearVelocity(btVector3(vec.x, vec.y, vec.z));
	}
}
