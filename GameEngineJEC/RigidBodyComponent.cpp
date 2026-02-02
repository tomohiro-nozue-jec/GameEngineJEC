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

/**
 * @brief RigidBodyComponentのコンストラクタ
 * @param owner 所有アクター
 * @param updateOrder 更新順序
 */
RigidBodyComponent::RigidBodyComponent(Actor* owner, int updateOrder)
	: Component(owner)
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

/**
 * @brief RigidBodyComponentのデストラクタ
 */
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

/**
 * @brief Bullet物理ワールドのアクション更新
 * @param collisionWorld 衝突ワールド
 * @param deltaTime 経過時間
 */
void RigidBodyComponent::updateAction(btCollisionWorld* collisionWorld, btScalar deltaTime)
{
	// 実装なし（必要に応じて拡張可能）
}

/**
 * @brief 剛体の初期化処理
 * ColliderComponentから形状・物理パラメータを取得し、btRigidBodyを生成
 */
void RigidBodyComponent::Start()
{
	btCollisionShape* colShape = nullptr;
	auto cc = this->GetOwner()->GetComponent<ColliderComponent>();
	if (!cc) {
		SDL_assert(false && "RigidBodyComponent requires ColliderComponent.");
	}

	colShape = cc->GetCollisionShape();
	mCenter = cc->GetCenter();
	mOwner->GetGame()->GetPhysWorldEx()->RemoveAction(cc);
	mOwner->GetGame()->GetPhysWorldEx()->RemoveCollisionObject(cc->GetGhostObject());
	cc->SetIsRigidBody(true);

	/// 動的オブジェクト生成
	btTransform startTransform;
	startTransform.setIdentity();
	auto pos = cc->GetPosition() + mCenter;
	startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
	startTransform.setRotation(btQuaternion(cc->GetRotation().x, cc->GetRotation().y, cc->GetRotation().z, cc->GetRotation().w));

	auto parent = cc->GetParent();
	if (parent) {
		auto parentWorld = parent->GetWorldTransform();
		parent->ComputeWorldTransform();
		auto parentPos = parent->GetWorldTransform().GetTranslation();
		auto parentRot = Quaternion::GetRotation(parentWorld);

		btTransform startParentTransform;
		startParentTransform.setIdentity();
		startParentTransform.setOrigin(btVector3(parentPos.x, parentPos.y, parentPos.z));
		startParentTransform.setRotation(btQuaternion(parentRot.x, parentRot.y, parentRot.z, parentRot.w));

		startTransform = startParentTransform * startTransform;
	}

	btScalar mass(mMass);

	// 質量が0でなければ動的
	bool isDynamic = (mass > 0.00001f);

	// 慣性テンソルを計算
	btVector3 localInertia(0, 0, 0);
	if (isDynamic && colShape)
		colShape->calculateLocalInertia(mass, localInertia);

	// MotionState推奨（補間・同期用）
	mpMyMotionState = new btDefaultMotionState(startTransform);
	btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, mpMyMotionState, colShape, localInertia);
	mpRigitBody = new btRigidBody(rbInfo);
	mpRigitBody->setUserPointer((void*)cc);
	mpRigitBody->setFriction(cc->GetFriction());
	mpRigitBody->setRestitution(cc->GetRestitution());

	// 質量0ならキネマティックとして挙動させる
	if (!isDynamic)
	{
		mpRigitBody->setCollisionFlags(mpRigitBody->getCollisionFlags() | btCollisionObject::CF_KINEMATIC_OBJECT);
		mpRigitBody->setActivationState(DISABLE_DEACTIVATION);
		// 必要なら回転/移動の軸制限もここで設定（例：回転を禁止）
		// mpRigitBody->setAngularFactor(btVector3(0,0,0));
	}

	mOwner->GetGame()->GetPhysWorldEx()->AddRigitBody(mpRigitBody);

	SetLinearFactor(mLinearFactor);
	SetAngularFactor(mAngularFactor);
	SetLinearVelocity(mLinearVelocity);
	ApplyForce(mForce, mForcePos);
	SetGravity(mGravity);
}

/**
 * @brief 毎フレーム更新処理
 * @param deltaTime 経過時間
 */
void RigidBodyComponent::Update(float deltaTime)
{
	if (mpRigitBody) {

#if 0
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
#else
		//物理演算結果からワールド変換行列を取得
		btTransform trans = mpRigitBody->getWorldTransform();
		Vector3 pos;
		pos.x = float(trans.getOrigin().getX());
		pos.y = float(trans.getOrigin().getY());
		pos.z = float(trans.getOrigin().getZ());
		auto _qt = trans.getRotation();
		Quaternion qt;
		qt.Set((float)_qt.getX(), (float)_qt.getY(), (float)_qt.getZ(), (float)_qt.getW());

		// スケール→回転→平行移動の順でワールド変換行列を作成
		Matrix4 localTransform = Matrix4::CreateFromQuaternion(qt);
		localTransform *= Matrix4::CreateTranslation(pos);

		if (mOwner->GetRootComponent()->GetParent())
		{
			//逆行列をもとめる
			auto inv = mOwner->GetRootComponent()->GetParent()->GetWorldTransform();
			inv.Invert();

			//ローカル変換行列を求める
			localTransform = localTransform * inv;
		}

		mOwner->SetPosition(localTransform.GetTranslation() - mCenter);
		mOwner->SetRotation(Quaternion::GetRotation(localTransform));
#endif
	}
}

/**
 * @brief btRigidBodyインスタンス取得
 * @return btRigidBodyポインタ
 */
btRigidBody* RigidBodyComponent::GetRigitBody() {
	return mpRigitBody;
}

/**
 * @brief 剛体の線形移動可能軸を設定
 * @param vec 各軸の有効/無効 (1.0:有効, 0.0:無効)
 */
void RigidBodyComponent::SetLinearFactor(const Vector3& vec)
{
	mLinearFactor = vec;
	if (mpRigitBody) {
		mpRigitBody->activate(true);
		mpRigitBody->setLinearFactor(btVector3(vec.x, vec.y, vec.z));
	}
}

/**
 * @brief 剛体の回転可能軸を設定
 * @param vec 各軸の有効/無効 (1.0:有効, 0.0:無効)
 */
void RigidBodyComponent::SetAngularFactor(const Vector3& vec)
{
	mAngularFactor = vec;
	if (mpRigitBody) {
		mpRigitBody->activate(true);
		mpRigitBody->setAngularFactor(btVector3(vec.x, vec.y, vec.z));
	}
}

/**
 * @brief 重力加速度ベクトルを設定
 * @param vec 重力ベクトル
 */
void RigidBodyComponent::SetGravity(const Vector3& vec)
{
	mGravity = vec;
	if (mpRigitBody) {
		mpRigitBody->activate(true);
		mpRigitBody->setGravity(btVector3(vec.x, vec.y, vec.z));
	}
}

/**
 * @brief 指定位置に力を加える
 * @param force 力ベクトル
 * @param pos 力を加える位置（ワールド座標）
 */
void RigidBodyComponent::ApplyForce(const Vector3& force, const Vector3& pos)
{
	mForce = force;
	mForcePos = pos;
	if (mpRigitBody) {
		mpRigitBody->activate(true);
		mpRigitBody->applyForce(btVector3(force.x, force.y, force.z), btVector3(pos.x, pos.y, pos.z));
	}
}

/**
 * @brief 剛体の中心にインパルス（瞬間的な力）を加える
 * @param force インパルスベクトル
 */
void RigidBodyComponent::ApplyCentralImpulse(const Vector3& force)
{
	mForce = force;
	if (mpRigitBody) {
		mpRigitBody->activate(true);
		mpRigitBody->applyCentralImpulse(btVector3(force.x, force.y, force.z));
	}
}

/**
 * @brief 線形速度を設定
 * @param vec 速度ベクトル
 */
void RigidBodyComponent::SetLinearVelocity(const Vector3& vec)
{
	mLinearVelocity = vec;
	if (mpRigitBody) {
		mpRigitBody->activate(true);
		mpRigitBody->setLinearVelocity(btVector3(vec.x, vec.y, vec.z));
	}
}