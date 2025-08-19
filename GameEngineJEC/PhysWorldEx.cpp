// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "PhysWorldEx.h"
#include "RigidBodyComponent.h"
#include "ColliderComponent.h"
#include "Actor.h"

#pragma warning(disable : 4099)
#include "btBulletDynamicsCommon.h"
#include "BulletCollision/CollisionDispatch/btGhostObject.h"
#include "BulletDynamics/Character/btKinematicCharacterController.h"
#include "BulletCollision/NarrowPhaseCollision/btRaycastCallback.h"
#pragma warning(default : 4099)

/// @file PhysWorldEx.cpp
/// @brief 3D物理ワールド拡張クラスの実装

/**
 * @brief Bullet物理ワールド拡張クラスのコンストラクタ
 * @param game ゲームインスタンス
 */
PhysWorldEx::PhysWorldEx(Game* game)
    : mGame(game)
    , mpCollisionConfiguration(nullptr)
    , mpDispatcher(nullptr)
    , mpBroadphase(nullptr)
    , mpSolver(nullptr)
    , mpWorld(nullptr)
{
}


static void ContactStartedCallBack(btPersistentManifold* const& manifold)
{
	//printf("Started\n");

	ColliderComponent* cc0 = (ColliderComponent*)manifold->getBody0()->getUserPointer();
	ColliderComponent* cc1 = (ColliderComponent*)manifold->getBody1()->getUserPointer();
	auto body0 = (btCollisionObject*)manifold->getBody0();
	auto body1 = (btCollisionObject*)manifold->getBody1();

	if (cc0->IsEnter(body1)) {
		Collision other;

		other.mCollider= body1->getCollisionShape();
		auto point= manifold->getContactPoint(0).getPositionWorldOnB();
		other.mPoint.Set((float)point.getX(), (float)point.getY(), (float)point.getZ());
		auto normal= manifold->getContactPoint(0).m_normalWorldOnB;
		other.mNormal.Set((float)normal.getX(), (float)normal.getY(), (float)normal.getZ());
		other.mImpulse= (float)(manifold->getContactPoint(0).getAppliedImpulse());
		other.mActor= cc1->GetOwner();
		other.mRBComponet= cc1->GetOwner()->GetComponent<RigidBodyComponent>();
		other.mTransform= cc1->GetOwner()->GetWorldTransform();
		if (cc0->IsTrigger()) {
			cc0->GetOwner()->OnTriggerEnter( other);
		}
		else {
			cc0->GetOwner()->OnCollisionEnter( other);
		}
		cc0->IncCount(body1);
	}

	if (cc1->IsEnter(body0)) {
		Collision other;

		other.mCollider = body0->getCollisionShape();
		auto point = manifold->getContactPoint(0).getPositionWorldOnA();
		other.mPoint.Set((float)point.getX(), (float)point.getY(), (float)point.getZ());
		auto normal = manifold->getContactPoint(0).m_normalWorldOnB * (-1.f);
		other.mNormal.Set((float)normal.getX(), (float)normal.getY(), (float)normal.getZ());
		other.mImpulse = (float)(manifold->getContactPoint(0).getAppliedImpulse());
		other.mActor = cc0->GetOwner();
		other.mRBComponet = cc0->GetOwner()->GetComponent<RigidBodyComponent>();
		other.mTransform = cc0->GetOwner()->GetWorldTransform();
		if (cc1->IsTrigger()) {
			cc1->GetOwner()->OnTriggerEnter(other);
		}
		else {
			cc1->GetOwner()->OnCollisionEnter(other);
		}
		cc1->IncCount(body0);
	}
}

static  bool ContactProcessedCallBack(btManifoldPoint& cp, void* body0, void* body1)
{
	//printf("Processed\n");
	ColliderComponent* cc0 = (ColliderComponent*)((btCollisionObject*)body0)->getUserPointer();
	ColliderComponent* cc1 = (ColliderComponent*)((btCollisionObject*)body1)->getUserPointer();

	if (!cc0->IsStayEx((btCollisionObject*)body1)) {
		if (cc0->IsTrigger()) {
			cc0->GetOwner()->OnTriggerStay();
		}
		else {
			cc0->GetOwner()->OnCollisionStay();
		}
		cc0->SetIsStayEx((btCollisionObject*)body1, true);
	}

	if (!cc1->IsStayEx((btCollisionObject*)body0)) {
		//printf("Processed cc1\n");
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
	//printf("Ended\n");
	ColliderComponent* cc0 = (ColliderComponent*)manifold->getBody0()->getUserPointer();
	ColliderComponent* cc1 = (ColliderComponent*)manifold->getBody1()->getUserPointer();
	auto body0 = (btCollisionObject*)manifold->getBody0();
	auto body1 = (btCollisionObject*)manifold->getBody1();

	if (cc0->IsExit(body1)) {
		Collision other;

		other.mCollider = body1->getCollisionShape();
		//auto point = manifold->getContactPoint(0).getPositionWorldOnB();
		//other.mPoint.Set(point.getX(), point.getY(), point.getZ());
		//auto normal = manifold->getContactPoint(0).m_normalWorldOnB;
		//other.mNormal.Set(normal.getX(), normal.getY(), normal.getZ());
		//other.mImpulse = manifold->getContactPoint(0).getAppliedImpulse();
		other.mActor = cc1->GetOwner();
		other.mRBComponet = cc1->GetOwner()->GetComponent<RigidBodyComponent>();
		other.mTransform = cc1->GetOwner()->GetWorldTransform();

		if (cc0->IsTrigger()) {
			cc0->GetOwner()->OnTriggerExit(other);
		}
		else {
			cc0->GetOwner()->OnCollisionExit(other);
		}
		cc0->ClearCount(body1);
	}

	if (cc1->IsExit(body0)) {
		Collision other;

		other.mCollider = body0->getCollisionShape();
		//auto point = manifold->getContactPoint(0).getPositionWorldOnA();
		//other.mPoint.Set(point.getX(), point.getY(), point.getZ());
		//auto normal = manifold->getContactPoint(0).m_normalWorldOnB*(-1.f);
		//other.mNormal.Set(normal.getX(), normal.getY(), normal.getZ());
		//other.mImpulse = manifold->getContactPoint(0).getAppliedImpulse();
		other.mActor = cc0->GetOwner();
		other.mRBComponet = cc0->GetOwner()->GetComponent<RigidBodyComponent>();
		other.mTransform = cc0->GetOwner()->GetWorldTransform();
		if (cc1->IsTrigger()) {
			cc1->GetOwner()->OnTriggerExit(other);
		}
		else {
			cc1->GetOwner()->OnCollisionExit(other);
		}
		cc1->ClearCount(body0);
	}
}

static bool ContactDestroyedCallBack(void* userPersistentData)
{
	//printf("Destroyed");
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
	mpWorld->setGravity(btVector3(0, 0, -980.f));

	gContactStartedCallback = ContactStartedCallBack;
	gContactProcessedCallback = ContactProcessedCallBack;
	gContactEndedCallback = ContactEnedCallBack;
	gContactDestroyedCallback = ContactDestroyedCallBack;

	mpWorld->getPairCache()->setInternalGhostPairCallback(new btGhostPairCallback());

	return true;
}

void PhysWorldEx::Shutdown()
{
	if (mpWorld) delete mpWorld;
	if (mpSolver) delete mpSolver;
	if (mpBroadphase) delete mpBroadphase;
	if (mpDispatcher) delete mpDispatcher;
	if (mpCollisionConfiguration) delete mpCollisionConfiguration;
}

void PhysWorldEx::Update(float deltaTime)
{
	//printf("PhysWorldEx::Update()\n");
	if (!mpWorld) return;

#if 0
	mpWorld->stepSimulation(deltaTime, 10);
#else
	// 計算は1/120　秒で
	mpWorld->stepSimulation(deltaTime, 10, 1.f / 120.f);
#endif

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

void PhysWorldEx::AddAction(btActionInterface* controller)
{
	mpWorld->addAction(controller);
}

void PhysWorldEx::RemoveAction(btActionInterface* controller)
{
	mpWorld->removeAction(controller);
}

void PhysWorldEx::RayTest(Vector3& _from, Vector3& _to)
{
	btVector3 from( _from.x, _from.y, _from.z);
	btVector3 to(_to.x, _to.y, _to.z);
	btCollisionWorld::AllHitsRayResultCallback  rayCallback( from, to);

	rayCallback.m_flags |= btTriangleRaycastCallback::kF_KeepUnflippedNormal;
	rayCallback.m_flags |= btTriangleRaycastCallback::kF_UseSubSimplexConvexCastRaytest;

	mpWorld->rayTest(from, to, rayCallback);

	for (int i = 0; i < rayCallback.m_hitFractions.size(); i++)
	{
		printf("rayCallback.hasHit()\n");

		ColliderComponent* cc= (ColliderComponent*)rayCallback.m_collisionObjects[i]->getUserPointer();
		auto a= cc->GetOwner();
	}
}