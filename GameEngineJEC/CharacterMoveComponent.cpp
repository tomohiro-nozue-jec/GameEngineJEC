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
	:Component(owner, updateOrder)
	, mpCharacterController(nullptr)
	, mStepHeight(0.5)
	, mSlopeRadians(Math::ToRadians(45.0))
	, mpColliderComponent(nullptr)						
{
}

/**
 * @brief デストラクタ
 */
CharacterMoveComponent::~CharacterMoveComponent()
{
    if (mpCharacterController) {
        mOwner->GetGame()->GetPhysWorldEx()->RemoveAction(mpCharacterController);
        delete mpCharacterController;
        mpCharacterController = nullptr;
    }
}

/**
 * @brief 衝突オブジェクト初期化
 */
void CharacterMoveComponent::InitCollisionObject(float stepHeight, float slopeRadians)
{
    if (mpCharacterController)
    {
        SDL_Log("CharacterMoveComponent::InitCollisionObject: Already Initialized");
        exit(1);
    }

    mpColliderComponent = this->GetOwner()->GetComponent<ColliderComponent>();
    if (mpColliderComponent) {
        auto pGhostObject = mpColliderComponent->GetGhostObject();
        auto pColShape = mpColliderComponent->GetCollisionShape();

        mOwner->GetGame()->GetPhysWorldEx()->RemoveCollisionObject(pGhostObject);
        mOwner->GetGame()->GetPhysWorldEx()->RemoveAction(mpColliderComponent);
        mpColliderComponent->SetIsRigidBody(true);

        // キャラクターコントローラ用のゴーストオブジェクトを作成
        pGhostObject->setCollisionFlags(pGhostObject->getCollisionFlags() | btCollisionObject::CF_CHARACTER_OBJECT);
        mpCharacterController = new btKinematicCharacterController(pGhostObject, (btConvexShape*)pColShape, stepHeight, btVector3(0, 0, 1.0));
        mpCharacterController->setMaxSlope(slopeRadians);

        // キャラクターコントローラを物理ワールドに追加
        // キャラクターコントローラのゴーストオブジェクトを衝突オブジェクトとして追加
        // btBroadphaseProxy::CharacterFilterを使用して、キャラクターコントローラのゴーストオブジェクトが他のオブジェクトと衝突するように設定
        // btBroadphaseProxy::StaticFilter | btBroadphaseProxy::CharacterFilter | btBroadphaseProxy::DefaultFilterを使用して、キャラクターコントローラのゴーストオブジェクトが静的オブジェクト、キャラクターコントローラ、その他のオブジェクトと衝突するように設定
        // これにより、キャラクターコントローラが地形や他のキャラクターと衝突するようになります
        mOwner->GetGame()->GetPhysWorldEx()->AddCollisionObject(pGhostObject, btBroadphaseProxy::CharacterFilter, btBroadphaseProxy::StaticFilter | btBroadphaseProxy::CharacterFilter | btBroadphaseProxy::DefaultFilter);
        mOwner->GetGame()->GetPhysWorldEx()->AddAction(mpCharacterController);

        // キャラクターコントローラのゴーストオブジェクトを非アクティブ化しないように設定
        pGhostObject->setActivationState(DISABLE_DEACTIVATION);
    }
    else
    {
        SDL_Log("CharacterMoveComponent requires ColliderComponent.");
        exit(1);
    }
}

/**
 * @brief 更新処理
 */
void CharacterMoveComponent::Update(float deltaTime)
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

/**
 * @brief 更新後処理
 */
void CharacterMoveComponent::UpdateAfter(float deltaTime)
{
    inputVector = Vector3::Zero;
}

/**
 * @brief 歩行方向を設定
 */
void CharacterMoveComponent::SetWalkDirection(const Vector3& walkDirection)
{
	//計算は1/120秒ので、バイアス0.5をかける
	//Bullet側でどうにかする予定。CharacterControllerのバグ？
    mpCharacterController->setWalkDirection(btVector3(walkDirection.x * 0.5f, walkDirection.y * 0.5f, walkDirection.z*0.5f));
}

/**
 * @brief 角速度（ラディアン）を設定
 */
void CharacterMoveComponent::SetAngularVelocity(const Vector3& velocity)
{
	//SetWalkDirectionとちなって、こっちは大丈夫みたい。。。
    mpCharacterController->setAngularVelocity(btVector3(velocity.x, velocity.y, velocity.z));
}

/**
 * @brief 落下速度を設定
 */
void CharacterMoveComponent::SetFallSpeed(float fallSpeed)
{
    mpCharacterController->setFallSpeed(fallSpeed);
}

/**
 * @brief 反発係数を設定
 */
void CharacterMoveComponent::SetRestitution(float rest)
{
    mpCharacterController->getGhostObject()->setRestitution(rest);
}

/**
 * @brief 重力を設定
 */
void CharacterMoveComponent::SetGravity(const Vector3& gravity)
{
    mpCharacterController->setGravity(btVector3(gravity.x, gravity.y, gravity.z));
}

/**
 * @brief 位置再計算
 */
void CharacterMoveComponent::ReloadTranslate()
{
    btTransform startTransform;
    startTransform.setIdentity();
    auto pos = mOwner->GetPosition() + mpColliderComponent->GetCenter();
    startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
    startTransform.setRotation(btQuaternion(mOwner->GetRotation().x, mOwner->GetRotation().y, mOwner->GetRotation().z, mOwner->GetRotation().w));
    mpColliderComponent->GetGhostObject()->setWorldTransform(startTransform);
}

/**
 * @brief 地面に接地しているか
 */
bool CharacterMoveComponent::OnGround() const
{
    return mpCharacterController->onGround();
}

/**
 * @brief インパルスを加える
 */
void CharacterMoveComponent::ApplyImpulse(const Vector3& v)
{
    mpCharacterController->applyImpulse(btVector3(v.x, v.y, v.z));
}

/**
 * @brief 現在の線形速度を取得
 */
const Vector3 CharacterMoveComponent::GetLinearVelocity() const
{
    btVector3 vec= mpCharacterController->getLinearVelocity();
    return Vector3((float)vec.getX(), (float)vec.getY(), (float)vec.getZ());
}

/**
 * @brief 入力ベクトルを加算
 */
void CharacterMoveComponent::AddInputVector(const Vector3& inputVector)
{
    this->inputVector += inputVector;
}
