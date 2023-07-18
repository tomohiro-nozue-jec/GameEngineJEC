// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma warning(disable:4099)

#include "RigidBody2DComponent.h"
#include "Collider2DComponent.h"
#include "Actor.h"
#include "Game.h"
#include "PhysBox2D.h"

RigidBody2DComponent::RigidBody2DComponent(Actor* owner, int updateOrder)
	:Component(owner)
	, mCenter(Vector3::Zero)
	, mLinearFactor(Vector3(1.f, 1.f, 1.f))
	, mAngularFactor(Vector3(1.f, 1.f, 1.f))
	, mGravity(Vector3(0, 0, -9.8f * 100.f))
	, mForce(Vector3::Zero)
	, mForcePos(Vector3::Zero)
	, mMass(10.f)
	, mLinearVelocity(Vector3::Zero)
{
	mOwner->GetGame()->GetPhysBox2D()->AddRigidBody2DComponent(this);
}

RigidBody2DComponent::~RigidBody2DComponent()
{
	mOwner->GetGame()->GetPhysBox2D()->RemoveRigidBody2DComponent(this);
}

void RigidBody2DComponent::Start()
{
	auto c2dc = this->GetOwner()->GetComponent<Collider2DComponent>();
	if (c2dc) {
		mCenter = c2dc->GetCenter();
		c2dc->GetBody()->SetType(b2_dynamicBody);
		c2dc->SetIsRigidBody(true);
	}
}

void RigidBody2DComponent::Update(float deltaTime)
{
	auto c2dc = this->GetOwner()->GetComponent<Collider2DComponent>();
	if (c2dc) {
		c2dc->GetBody()->GetPosition();
		Vector3 pos;
		pos.x= float(c2dc->GetBody()->GetPosition().x)*100.f;
		pos.y= float(c2dc->GetBody()->GetPosition().y)*100.f;
		mOwner->SetPosition(pos - mCenter);

		mOwner->SetRotation(Quaternion(Vector3::UnitZ, c2dc->GetBody()->GetAngle()));
	}
}



//void RigidBodyComponent::Start()
//{
//	btCollisionShape* colShape = nullptr;
//	auto cc = this->GetOwner()->GetComponent<ColliderComponent>();
//	if (cc) {
//		colShape = cc->GetCollisionShape();
//		mCenter = cc->GetCenter();
//		mOwner->GetGame()->GetPhysWorldEx()->RemoveAction(cc);
//		mOwner->GetGame()->GetPhysWorldEx()->RemoveCollisionObject(cc->GetGhostObject());
//		cc->SetIsRigidBody(true);
//	}
//
//	/// Create Dynamic Objects
//	btTransform startTransform;
//	startTransform.setIdentity();
//	auto pos = mOwner->GetPosition() + mCenter;
//	startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
//	startTransform.setRotation(btQuaternion(mOwner->GetRotation().x, mOwner->GetRotation().y, mOwner->GetRotation().z, mOwner->GetRotation().w));
//
//	btScalar mass(mMass);
//
//	//rigidbody is dynamic if and only if mass is non zero, otherwise static
//	bool isDynamic = (mass > 0.00001f);
//
//	btVector3 localInertia(0, 0, 0);
//	if (isDynamic && colShape)
//		colShape->calculateLocalInertia(mass, localInertia);
//
//	//using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
//	mpMyMotionState = new btDefaultMotionState(startTransform);
//	btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, mpMyMotionState, colShape, localInertia);
//	mpRigidBody = new btRigidBody(rbInfo);
//	mpRigidBody->setUserPointer((void*)cc);
//	mpRigidBody->setFriction(cc->GetFriction());
//	mpRigidBody->setRestitution(cc->GetRestitution());
//
//	mOwner->GetGame()->GetPhysWorldEx()->AddRigidBody(mpRigidBody);
//
//	SetLinearFactor(mLinearFactor);
//	SetAngularFactor(mAngularFactor);
//	SetLinearVelocity(mLinearVelocity);
//	ApplyForce(mForce, mForcePos);
//	SetGravity(mGravity);
//}
//
//void RigidBodyComponent::Update(float deltaTime)
//{
//	// Base class update moves based on forward speed
//	if (mpRigidBody) {
//		btTransform trans = mpRigidBody->getWorldTransform();
//
//		Vector3 pos;
//		pos.x = float(trans.getOrigin().getX());
//		pos.y = float(trans.getOrigin().getY());
//		pos.z = float(trans.getOrigin().getZ());
//		mOwner->SetPosition(pos - mCenter);
//
//		auto _qt = trans.getRotation();
//		Quaternion qt;
//		qt.Set((float)_qt.getX(), (float)_qt.getY(), (float)_qt.getZ(), (float)_qt.getW());
//		mOwner->SetRotation(qt);
//	}
//}
//
//btRigidBody* RigidBodyComponent::GetRigidBody() {
//	return mpRigidBody;
//}
//
//void RigidBodyComponent::SetLinearFactor(const Vector3 &vec)
//{
//	mLinearFactor = vec;
//	if (mpRigidBody) {
//		mpRigidBody->activate(true);
//		mpRigidBody->setLinearFactor(btVector3(vec.x, vec.y, vec.z));
//	}
//}
//
//void RigidBodyComponent::SetAngularFactor(const Vector3 &vec)
//{
//	mAngularFactor = vec;
//	if (mpRigidBody) {
//		mpRigidBody->activate(true);
//		mpRigidBody->setAngularFactor(btVector3(vec.x, vec.y, vec.z));
//	}
//}
//
//void RigidBodyComponent::SetGravity(const Vector3& vec)
//{
//	mGravity = vec;
//	if (mpRigidBody) {
//		mpRigidBody->activate(true);
//		mpRigidBody->setGravity(btVector3(vec.x, vec.y, vec.z));
//	}
//}
//
//void RigidBodyComponent::ApplyForce(const Vector3& force, const Vector3& pos)
//{
//	mForce = force;
//	mForcePos = pos;
//	if (mpRigidBody) {
//		mpRigidBody->activate(true);
//		mpRigidBody->applyForce(btVector3(force.x, force.y, force.z), btVector3(pos.x, pos.y, pos.z));
//	}
//}
//
//void RigidBodyComponent::ApplyCentralImpulse(const Vector3& force)
//{
//	mForce = force;
//	if (mpRigidBody) {
//		mpRigidBody->activate(true);
//		mpRigidBody->applyCentralImpulse(btVector3(force.x, force.y, force.z));
//	}
//}
//
//void RigidBodyComponent::SetLinearVelocity(const Vector3& vec)
//{
//	mLinearVelocity = vec;
//	if (mpRigidBody) {
//		mpRigidBody->activate(true);
//		mpRigidBody->setLinearVelocity(btVector3(vec.x, vec.y, vec.z));
//	}
//}
