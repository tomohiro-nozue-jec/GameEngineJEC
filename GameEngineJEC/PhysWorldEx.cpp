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


/// @brief ナロー判定のカスタムコールバック
/// @param collisionPair 衝突ペア
/// @param dispatcher 衝突ディスパッチャ
/// @param dispatchInfo ディスパッチ情報
/// @note キャラクターと動かない床・壁のナロー判定だけをスキップするように修正
static void CustomNearCallback(btBroadphasePair& collisionPair, btCollisionDispatcher& dispatcher, const btDispatcherInfo& dispatchInfo)
{
	btCollisionObject* body0 = (btCollisionObject*)collisionPair.m_pProxy0->m_clientObject;
	btCollisionObject* body1 = (btCollisionObject*)collisionPair.m_pProxy1->m_clientObject;

	if (body0 && body1)
	{
		bool isGhost0 = (body0->getInternalType() == btCollisionObject::CO_GHOST_OBJECT);
		bool isGhost1 = (body1->getInternalType() == btCollisionObject::CO_GHOST_OBJECT);

		if (isGhost0 || isGhost1)
		{
			// 修正ポイント：isStaticOrKinematicObject() をやめ、
			// 「片方がゴースト」かつ「もう片方が純粋なStatic（質量を持たない静的物）」の時だけ弾く
			bool isStatic0 = body0->isStaticObject() && !body0->isKinematicObject();
			bool isStatic1 = body1->isStaticObject() && !body1->isKinematicObject();

			if ((isGhost0 && isStatic1) || (isGhost1 && isStatic0))
			{
				// キャラクターと動かない床・壁のナロー判定だけをスキップ（警告防止）
				return;
			}
		}
	}

	// それ以外の組み合わせ（キャラクター同士、動く物体など）は通常通り一発で押し戻す
	dispatcher.defaultNearCallback(collisionPair, dispatcher, dispatchInfo);
}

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
	, mpRigitBodyComponents()
	, mpColliderComponents()
{
}

/**
 * @brief 衝突開始時のコールバック
 * @param manifold 衝突情報
 */
static void ContactStartedCallBack(btPersistentManifold* const& manifold)
{
	ColliderComponent* cc0 = (ColliderComponent*)manifold->getBody0()->getUserPointer();
	ColliderComponent* cc1 = (ColliderComponent*)manifold->getBody1()->getUserPointer();
	auto body0 = (btCollisionObject*)manifold->getBody0();
	auto body1 = (btCollisionObject*)manifold->getBody1();

	if (cc0->IsEnter(body1)) {
		Collision other;
		other.mCollider = body1->getCollisionShape();
		auto point = manifold->getContactPoint(0).getPositionWorldOnB();
		other.mPoint.Set((float)point.getX(), (float)point.getY(), (float)point.getZ());
		auto normal = manifold->getContactPoint(0).m_normalWorldOnB;
		other.mNormal.Set((float)normal.getX(), (float)normal.getY(), (float)normal.getZ());
		other.mImpulse = (float)(manifold->getContactPoint(0).getAppliedImpulse());
		other.mActor = cc1->GetOwner();
		other.mRBComponet = cc1->GetOwner()->GetComponent<RigidBodyComponent>();
		other.mTransform = cc1->GetOwner()->GetWorldTransform();
		if (cc0->IsTrigger()) {
			cc0->GetOwner()->OnTriggerEnter(other);
		}
		else {
			cc0->GetOwner()->OnCollisionEnter(other);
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

/**
 * @brief 衝突継続時のコールバック
 * @param cp マニフォールドポイント
 * @param body0 衝突オブジェクト0
 * @param body1 衝突オブジェクト1
 * @return true
 */
static bool ContactProcessedCallBack(btManifoldPoint& cp, void* body0, void* body1)
{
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

/**
 * @brief 衝突終了時のコールバック
 * @param manifold 衝突情報
 */
static void ContactEnedCallBack(btPersistentManifold* const& manifold)
{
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

/**
 * @brief 衝突破棄時のコールバック
 * @param userPersistentData ユーザーデータ
 * @return true
 */
static bool ContactDestroyedCallBack(void* userPersistentData)
{
	return true;
}

/**
 * @brief 物理ワールドの初期化
 * @return 成功時true
 */
bool PhysWorldEx::Initialize()
{
	mpCollisionConfiguration = new btDefaultCollisionConfiguration();
	mpDispatcher = new btCollisionDispatcher(mpCollisionConfiguration);

	// 作成したディスパッチャーに独自のニアコールバックを設定します
	mpDispatcher->setNearCallback(CustomNearCallback);

	mpBroadphase = new btDbvtBroadphase();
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

/**
 * @brief 物理ワールドの終了処理
 */
void PhysWorldEx::Shutdown()
{
	if (mpWorld) delete mpWorld;
	if (mpSolver) delete mpSolver;
	if (mpBroadphase) delete mpBroadphase;
	if (mpDispatcher) delete mpDispatcher;
	if (mpCollisionConfiguration) delete mpCollisionConfiguration;
}

/**
 * @brief 物理ワールドの更新
 * @param deltaTime 経過時間
 */
void PhysWorldEx::Update(float deltaTime)
{
	if (!mpWorld) return;

#if 0
	mpWorld->stepSimulation(deltaTime, 10);
#else
	// 計算は1/120　秒で
	mpWorld->stepSimulation(deltaTime, 10, 1.f / 120.f);
#endif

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
		// 位置情報のデバッグ出力（必要に応じて有効化）
		// printf("world pos object %d = %f,%f,%f\n", j, float(trans.getOrigin().getX()), float(trans.getOrigin().getY()), float(trans.getOrigin().getZ()));
	}
}

/**
 * @brief 剛体コンポーネントを追加
 * @param pRigitBodyComponent 追加するコンポーネント
 */
void PhysWorldEx::AddRigitBodyComponent(RigidBodyComponent* pRigitBodyComponent)
{
	mpRigitBodyComponents.emplace_back(pRigitBodyComponent);
}

/**
 * @brief 剛体コンポーネントを削除
 * @param pRigitBodyComponent 削除するコンポーネント
 */
void PhysWorldEx::RemoveRigitBodyComponent(RigidBodyComponent* pRigitBodyComponent)
{
	auto iter = std::find(mpRigitBodyComponents.begin(), mpRigitBodyComponents.end(), pRigitBodyComponent);
	if (iter != mpRigitBodyComponents.end())
	{
		std::iter_swap(iter, mpRigitBodyComponents.end() - 1);
		mpRigitBodyComponents.pop_back();
	}
}

/**
 * @brief 剛体を追加
 * @param pRigitBody 追加する剛体
 */
void PhysWorldEx::AddRigitBody(btRigidBody* pRigitBody)
{
	mpWorld->addRigidBody(pRigitBody);
}

/**
 * @brief 剛体を削除
 * @param pRigitBody 削除する剛体
 */
void PhysWorldEx::RemoveRigitBody(btRigidBody* pRigitBody)
{
	mpWorld->removeRigidBody(pRigitBody);
}

/**
 * @brief コライダーコンポーネントを追加
 * @param pColliderComponent 追加するコンポーネント
 */
void PhysWorldEx::AddColliderComponent(ColliderComponent* pColliderComponent)
{
	mpColliderComponents.emplace_back(pColliderComponent);
}

/**
 * @brief コライダーコンポーネントを削除
 * @param pColliderComponent 削除するコンポーネント
 */
void PhysWorldEx::RemoveColliderComponent(ColliderComponent* pColliderComponent)
{
	auto iter = std::find(mpColliderComponents.begin(), mpColliderComponents.end(), pColliderComponent);
	if (iter != mpColliderComponents.end())
	{
		std::iter_swap(iter, mpColliderComponents.end() - 1);
		mpColliderComponents.pop_back();
	}
}

/**
 * @brief 衝突オブジェクトを追加
 * @param pCollisionObject 追加するオブジェクト
 */
void PhysWorldEx::AddCollisionObject(btCollisionObject* pCollisionObject)
{
	mpWorld->addCollisionObject(pCollisionObject);
}

/**
 * @brief 衝突オブジェクトを追加（フィルタ指定）
 * @param pCollisionObject 追加するオブジェクト
 * @param collisionFilterGroup フィルタグループ
 * @param collisionFilterMask フィルタマスク
 */
void PhysWorldEx::AddCollisionObject(btCollisionObject* pCollisionObject, int collisionFilterGroup, int collisionFilterMask)
{
	mpWorld->addCollisionObject(pCollisionObject, collisionFilterGroup, collisionFilterMask);
}

/**
 * @brief 衝突オブジェクトを削除
 * @param pCollisionObject 削除するオブジェクト
 */
void PhysWorldEx::RemoveCollisionObject(btCollisionObject* pCollisionObject)
{
	mpWorld->removeCollisionObject(pCollisionObject);
}

/**
 * @brief アクションを追加
 * @param controller 追加するアクション
 */
void PhysWorldEx::AddAction(btActionInterface* controller)
{
	mpWorld->addAction(controller);
}

/**
 * @brief アクションを削除
 * @param controller 削除するアクション
 */
void PhysWorldEx::RemoveAction(btActionInterface* controller)
{
	mpWorld->removeAction(controller);
}

/**
 * @brief レイキャストテスト（複数ヒット）
 * @param _from 始点
 * @param _to 終点
 * @param rayHitResults 衝突情報を格納する構造体
 */
void PhysWorldEx::RayTest(const Vector3& _from, const Vector3& _to, RayHitResults& rayHitResults)
{
	btVector3 from(_from.x, _from.y, _from.z);
	btVector3 to(_to.x, _to.y, _to.z);
	btCollisionWorld::AllHitsRayResultCallback rayCallback(from, to);

	rayCallback.m_flags |= btTriangleRaycastCallback::kF_KeepUnflippedNormal;
	rayCallback.m_flags |= btTriangleRaycastCallback::kF_UseSubSimplexConvexCastRaytest;

	mpWorld->rayTest(from, to, rayCallback);

	for (int i = 0; i < rayCallback.m_hitFractions.size(); i++)
	{
		auto cc = (ColliderComponent*)rayCallback.m_collisionObjects[i]->getUserPointer();
		rayHitResults.mpComponents.push_back(cc);
		rayHitResults.mpActors.push_back(cc->GetOwner());
		rayHitResults.lengthSqs.push_back((_from - cc->GetOwner()->GetPosition()).LengthSq());

		auto hitPoint = rayCallback.m_hitPointWorld[i];
		rayHitResults.mHitPoints.push_back(Vector3((float)hitPoint.getX(), (float)hitPoint.getY(), (float)hitPoint.getZ()));

		auto hitNormal = rayCallback.m_hitNormalWorld[i];
		rayHitResults.mHitNormals.push_back(Vector3((float)hitNormal.getX(), (float)hitNormal.getY(), (float)hitNormal.getZ()));

		rayHitResults.mHitFractions.push_back(rayCallback.m_hitFractions[i]);
	}
}

/**
 * @brief レイキャストテスト（最も近いヒットのみ）
 * @param _from 始点
 * @param _to 終点
 * @param actor ヒットしたアクター（出力）
 * @param component ヒットしたコンポーネント（出力）
 */
void PhysWorldEx::RayTestOne(const Vector3& _from, const Vector3& _to, Actor** actor, Component** component)
{
	RayHitResults rayHitResults;
	PhysWorldEx::RayTest(_from, _to, rayHitResults);

	int index = -1;
	for (int i = 0; i < rayHitResults.mpActors.size(); i++)
	{
		if (i == 0) {
			index = 0;
			continue;
		}
		if (rayHitResults.lengthSqs[i] < rayHitResults.lengthSqs[index]) {
			index = i;
		}
	}

	if (index >= 0)
	{
		if (actor) *actor = rayHitResults.mpActors[index];
		if (component) *component = rayHitResults.mpComponents[index];
	}
	else
	{
		if (actor) *actor = nullptr;
		if (component) *component = nullptr;
	}
}