// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma warning(disable:4099)

#include "PhysBox2D.h"
#include "Actor.h"
#include "box2d.h"
#include "Collider2DComponent.h"
#include "RigidBody2DComponent.h"



PhysBox2D::PhysBox2D(Game* game)
	:mGame(game)
	, mpWorld(nullptr)
	, mpContactListener(nullptr)
{
}

bool PhysBox2D::Initialize()
{
	// 重力の設定
	b2Vec2 gravity(0.f, -9.8f);

	// 物理世界の作成
	mpWorld = new b2World(gravity);

	mpContactListener = new MyContactListener();
	mpWorld->SetContactListener(mpContactListener);

	return true;
}

void PhysBox2D::Shutdown()
{
	if (mpWorld)
		delete mpWorld;

	if(mpContactListener)
		delete mpContactListener;
}

void PhysBox2D::Update(float deltaTime)
{
	// 物理世界の更新
	mpWorld->Step(deltaTime, 10, 4);

	for (b2Contact* contact = mpWorld->GetContactList(); contact; contact = contact->GetNext()) {
		if (contact->IsTouching()) {
			mpContactListener->StayContact(contact);
		}
	}
}

b2Body* PhysBox2D::AddRigidBody2D(b2BodyDef* pRigidBody2DDef)
{
	return mpWorld->CreateBody(pRigidBody2DDef);
}

void PhysBox2D::RemoveRigidBody2D(b2Body* pRigidBody2D)
{
	mpWorld->DestroyBody(pRigidBody2D);
}


void PhysBox2D::AddCollider2DComponent(Collider2DComponent* pCollider2DComponent)
{
	mpCollider2DComponents.push_back(pCollider2DComponent);
}

void PhysBox2D::RemoveCollider2DComponent(Collider2DComponent* pCollider2DComponent)
{
	auto iter = std::find(mpCollider2DComponents.begin(), mpCollider2DComponents.end(), pCollider2DComponent);
	if (iter != mpCollider2DComponents.end())
	{
		// Swap to end of vector and pop off (avoid erase copies)
		std::iter_swap(iter, mpCollider2DComponents.end() - 1);
		mpCollider2DComponents.pop_back();
	}
}


void MyContactListener::BeginContact(b2Contact* contact)
{
	//printf("BeginContact\n");

	b2Fixture* fixture0 = contact->GetFixtureA();
	b2Fixture* fixture1 = contact->GetFixtureB();
	b2Body* body0 = contact->GetFixtureA()->GetBody();
	b2Body* body1 = contact->GetFixtureB()->GetBody();

	// ユーザーデータを独自のデータ型にキャスト
	Collider2DComponent* cc0= (Collider2DComponent*)(body0->GetUserData().pointer);
	Collider2DComponent* cc1= (Collider2DComponent*)(body1->GetUserData().pointer);

	b2WorldManifold worldManifold;
	contact->GetWorldManifold(&worldManifold);
	// 衝突点
	b2Vec2 point = worldManifold.points[0];
	// 衝突時の法線
	auto normal= worldManifold.normal;


	if (cc0->IsEnter(body1)) {
		Collision2D other;
		other.mFixture = fixture1;
		other.mPoint= Vector3(point.x*100.f, point.y*100.f, 0.f);
		other.mNormal = Vector3(normal.x, normal.y, 0.f);
		other.mActor = cc1->GetOwner();
		other.mRBComponet = cc1->GetOwner()->GetComponent<RigidBody2DComponent>();
		other.mTransform = cc1->GetOwner()->GetWorldTransform();

		if (cc0->IsTrigger()) {
			cc0->GetOwner()->OnTriggerEnter2D(other);
		}
		else {
			cc0->GetOwner()->OnCollisionEnter2D(other);
		}
		cc0->IncCount(body1);
	}

	if (cc1->IsEnter(body0)) {
		Collision2D other;
		other.mFixture = fixture0;
		other.mPoint = Vector3(point.x * 100.f, point.y * 100.f, 0.f);
		other.mNormal = Vector3(-normal.x, -normal.y, 0.f);
		other.mActor = cc0->GetOwner();
		other.mRBComponet = cc0->GetOwner()->GetComponent<RigidBody2DComponent>();
		other.mTransform = cc0->GetOwner()->GetWorldTransform();

		if (cc1->IsTrigger()) {
			cc1->GetOwner()->OnTriggerEnter2D(other);
		}
		else {
			cc1->GetOwner()->OnCollisionEnter2D(other);
		}
		cc1->IncCount(body0);
	}
}


bool MyContactListener::StayContact(b2Contact* contact)
{
	//printf("StayContact\n");

	b2Fixture* fixture0 = contact->GetFixtureA();
	b2Fixture* fixture1 = contact->GetFixtureB();
	b2Body* body0 = fixture0->GetBody();
	b2Body* body1 = fixture1->GetBody();

	// ユーザーデータを独自のデータ型にキャスト
	Collider2DComponent* cc0 = (Collider2DComponent*)(body0->GetUserData().pointer);
	Collider2DComponent* cc1 = (Collider2DComponent*)(body1->GetUserData().pointer);

	if (!cc0->IsStayEx( body1)) {
		if (cc0->IsTrigger()) {
			cc0->GetOwner()->OnTriggerStay2D();
		}
		else {
			cc0->GetOwner()->OnCollisionStay2D();
		}
		cc0->SetIsStayEx( body1, true);
	}

	if (!cc1->IsStayEx( body0)) {
		//printf("Processed cc1\n");
		if (cc1->IsTrigger()) {
			cc1->GetOwner()->OnTriggerStay2D();
		}
		else {
			cc1->GetOwner()->OnCollisionStay2D();
		}
		cc1->SetIsStayEx( body0, true);
	}

	return true;
}


void MyContactListener::EndContact(b2Contact* contact)
{
	//printf("EndContact\n");

	b2Fixture* fixture0 = contact->GetFixtureA();
	b2Fixture* fixture1 = contact->GetFixtureB();
	b2Body* body0 = fixture0->GetBody();
	b2Body* body1 = fixture1->GetBody();

	// ユーザーデータを独自のデータ型にキャスト
	Collider2DComponent* cc0 = (Collider2DComponent*)(body0->GetUserData().pointer);
	Collider2DComponent* cc1 = (Collider2DComponent*)(body1->GetUserData().pointer);

	if (cc0->IsExit(body1)) {
		Collision2D other;
		other.mFixture = fixture1;
		other.mActor = cc1->GetOwner();
		other.mRBComponet = cc1->GetOwner()->GetComponent<RigidBody2DComponent>();

		if (cc0->IsTrigger()) {
			cc0->GetOwner()->OnTriggerExit2D(other);
		}
		else {
			cc0->GetOwner()->OnCollisionExit2D(other);
		}
		cc0->ClearCount(body1);
	}

	if (cc1->IsExit(body0)) {
		Collision2D other;
		other.mFixture = fixture0;
		other.mActor = cc0->GetOwner();
		other.mRBComponet = cc0->GetOwner()->GetComponent<RigidBody2DComponent>();

		if (cc1->IsTrigger()) {
			cc1->GetOwner()->OnTriggerExit2D(other);
		}
		else {
			cc1->GetOwner()->OnCollisionExit2D(other);
		}
		cc1->ClearCount(body0);
	}
}