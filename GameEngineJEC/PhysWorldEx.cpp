// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "PhysWorldEx.h"
#include "RigitBodyComponent.h"
#include "ColliderComponent.h"
#include "Actor.h"
#include "Bullet\btBulletDynamicsCommon.h"
#include "Bullet\BulletCollision\CollisionDispatch\btGhostObject.h"
#include "Bullet\BulletDynamics\Character\btKinematicCharacterController.h"


PhysWorldEx::PhysWorldEx(Game* game)
	:mGame(game)
	,mpCollisionConfiguration(nullptr)
	,mpDispatcher(nullptr)
	,mpBroadphase(nullptr)
	,mpSolver(nullptr)
	,mpWorld(nullptr)
{
}


static void ContactStartedCallBack(btPersistentManifold* const& manifold)
{
	printf("Started\n");

	ColliderComponent* cc0 = (ColliderComponent*)manifold->getBody0()->getUserPointer();
	ColliderComponent* cc1 = (ColliderComponent*)manifold->getBody1()->getUserPointer();

	//struct Collision cc0
	{
		//auto collider = cc1;
		auto contactCount = manifold->getNumContacts();
		auto actor = cc1->GetOwner();
		//auto rigitbody = cc1->GetRigitBody();
		auto transform = cc1->GetOwner()->GetWorldTransform();
	}

	if (cc0->IsTrigger()) {
		cc0->GetOwner()->OnTriggerEnter();
	}
	else {
		cc0->GetOwner()->OnCollisionEnter();
	}

	if (cc1->IsTrigger()) {
		cc1->GetOwner()->OnTriggerEnter();
	}
	else {
		cc1->GetOwner()->OnCollisionEnter();
	}
}

static  bool ContactProcessedCallBack(btManifoldPoint& cp, void* body0, void* body1)
{
	printf("Processed\n");

	ColliderComponent* cc0= (ColliderComponent* )((btCollisionObject*)body0)->getUserPointer();
	ColliderComponent* cc1 = (ColliderComponent*)((btCollisionObject*)body1)->getUserPointer();

	//struct Collider cc0
	{
		auto actor = cc1->GetOwner();
		//auto rigitbody = cc1->GetRigitBody();
		auto isTrigger = cc1->IsTrigger();
	}
	if (!cc0->IsStayEx((btCollisionObject*)body1)) {
		printf("Processed cc0\n");
		if (cc0->IsTrigger()) {
			cc0->GetOwner()->OnTriggerStay();
		}
		else {
			cc0->GetOwner()->OnCollisionStay();
		}
		cc0->SetIsStayEx((btCollisionObject*)body1, true);
	}

	if (!cc1->IsStayEx((btCollisionObject*)body0)) {
		printf("Processed cc1\n");
		if (cc1->IsTrigger()) {
			cc1->GetOwner()->OnTriggerStay();
		}
		else {
			cc1->GetOwner()->OnCollisionStay();
		}
		cc1->SetIsStayEx((btCollisionObject*)body0, true);
	}

	return true;
}

static void ContactEnedCallBack(btPersistentManifold* const& manifold)
{
	printf("Ended\n");
	ColliderComponent* cc0 = (ColliderComponent*)manifold->getBody0()->getUserPointer();
	if (cc0->IsTrigger()) {
		cc0->GetOwner()->OnTriggerExit();
	}
	else {
		cc0->GetOwner()->OnCollisionExit();
	}

	ColliderComponent* cc1 = (ColliderComponent*)manifold->getBody1()->getUserPointer();
	if (cc1->IsTrigger()) {
		cc1->GetOwner()->OnTriggerExit();
	}
	else {
		cc1->GetOwner()->OnCollisionExit();
	}
}

static bool ContactDestroyedCallBack(void* userPersistentData)
{
	printf("Destroyed");
	return true;
}


bool PhysWorldEx::Initialize()
{
	// 衝突検出方法の選択(デフォルトを選択)
	mpCollisionConfiguration = new btDefaultCollisionConfiguration();
	mpDispatcher = new btCollisionDispatcher(mpCollisionConfiguration);

	// ブロードフェーズ法の設定(Dynamic AABB tree method)
	mpBroadphase = new btDbvtBroadphase();

	// 拘束(剛体間リンク)のソルバ設定
	mpSolver = new btSequentialImpulseConstraintSolver();

	mpWorld = new btDiscreteDynamicsWorld(mpDispatcher, mpBroadphase, mpSolver, mpCollisionConfiguration);
	mpWorld->setGravity(btVector3(0, 0, -100.f));

	gContactStartedCallback = ContactStartedCallBack;
	gContactProcessedCallback = ContactProcessedCallBack;
	gContactEndedCallback = ContactEnedCallBack;
	gContactDestroyedCallback = ContactDestroyedCallBack;

	mpWorld->getPairCache()->setInternalGhostPairCallback(new btGhostPairCallback());

	return true;
}

void PhysWorldEx::Shutdown()
{
	if(mpWorld) delete mpWorld;
	if(mpSolver) delete mpSolver;
	if(mpBroadphase) delete mpBroadphase;
	if(mpDispatcher) delete mpDispatcher;
	if(mpCollisionConfiguration) delete mpCollisionConfiguration;
}

void PhysWorldEx::Update(float deltaTime)
{
	printf("PhysWorldEx::Update()\n");
	if (!mpWorld) return;

	mpWorld->stepSimulation(deltaTime, 10);

	//print positions of all objects
	for (int j = mpWorld->getNumCollisionObjects() - 1; j >= 0; j--)
	{
		btCollisionObject* obj = mpWorld->getCollisionObjectArray()[j];
		btRigidBody* body = btRigidBody::upcast(obj);
		btTransform trans;
		if (body && body->getMotionState())
		{
			body->getMotionState()->getWorldTransform(trans);
		}
		else
		{
			trans = obj->getWorldTransform();
		}
		//printf("world pos object %d = %f,%f,%f\n", j, float(trans.getOrigin().getX()), float(trans.getOrigin().getY()), float(trans.getOrigin().getZ()));
	}
}

void PhysWorldEx::AddRigitBodyComponent(RigidBodyComponent* pRigitBodyComponent)
{
	mpRigitBodyComponents.emplace_back(pRigitBodyComponent);
}

void PhysWorldEx::RemoveRigitBodyComponent(RigidBodyComponent* pRigitBodyComponent)
{
	auto iter = std::find(mpRigitBodyComponents.begin(), mpRigitBodyComponents.end(), pRigitBodyComponent);
	if (iter != mpRigitBodyComponents.end())
	{
		// Swap to end of vector and pop off (avoid erase copies)
		std::iter_swap(iter, mpRigitBodyComponents.end() - 1);
		mpRigitBodyComponents.pop_back();
	}
}

void PhysWorldEx::RemoveRigitBody(btRigidBody* pRigitBody)
{
	mpWorld->removeRigidBody(pRigitBody);
}

void PhysWorldEx::AddRigitBody(btRigidBody* pRigitBody)
{
	mpWorld->addRigidBody(pRigitBody);
}


void PhysWorldEx::AddColliderComponent(ColliderComponent* pColliderComponent)
{
	mpColliderComponents.emplace_back(pColliderComponent);
}

void PhysWorldEx::RemoveColliderComponent(ColliderComponent* pColliderComponent)
{
	auto iter = std::find(mpColliderComponents.begin(), mpColliderComponents.end(), pColliderComponent);
	if (iter != mpColliderComponents.end())
	{
		// Swap to end of vector and pop off (avoid erase copies)
		std::iter_swap(iter, mpColliderComponents.end() - 1);
		mpColliderComponents.pop_back();
	}
}

void PhysWorldEx::AddCollisionObject(btCollisionObject* pCollisionObject)
{
	mpWorld->addCollisionObject(pCollisionObject);
}

void PhysWorldEx::AddCollisionObject(btCollisionObject* pCollisionObject, int collisionFilterGroup = btBroadphaseProxy::StaticFilter, int collisionFilterMask = btBroadphaseProxy::AllFilter ^ btBroadphaseProxy::StaticFilter)
{
	mpWorld->addCollisionObject(pCollisionObject, collisionFilterGroup, collisionFilterMask);
}

void PhysWorldEx::RemoveCollisionObject(btCollisionObject* pCollisionObject)
{
	mpWorld->removeCollisionObject(pCollisionObject);
}

void PhysWorldEx::AddAction(btKinematicCharacterController* controller)
{
	mpWorld->addAction(controller);
}

void PhysWorldEx::RemoveAction(btKinematicCharacterController* controller)
{
	mpWorld->removeAction(controller);
}


