// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------


#include "BarActor.h"
#include "SkeletalMeshComponent.h"
#include "MoveComponent.h"
#include "Game.h"
#include "Renderer.h"
#include "Mesh.h"

#include "BoxColliderComponent.h"
#include "RigitBodyComponent.h"

#include "PhysWorldEx.h"
#include "btBulletDynamicsCommon.h"
#include "BulletCollision\CollisionDispatch\btGhostObject.h"
#include "BulletDynamics\Character\btKinematicCharacterController.h"

#include "InputSystem.h"

BarActor::BarActor(Game* game, Actor* parent)
	:Actor(game, parent)
{
	auto mc = new MeshComponent(this);
	mc->SetMesh(game->GetRenderer()->GetMesh("Assets/cube.gpmesh"));

	mMoveComp = new MoveComponent(this);
	mMoveComp->SetStrafeSpeed(5.f);

	SetPosition(Vector3(0.f, 0.f, 10.f));
	SetScale(Vector3(20.f, 100.f, 20.f));
	auto bcm = new BoxColliderComponent(this, false);
	bcm->InitCollisionObject(Vector3::Zero, GetScale() * 0.5f);
	bcm->SetFriction(0.f);
	bcm->SetRestitution(1.f);

	{
		/// Create Dynamic Objects
		btTransform startTransform;
		startTransform.setIdentity();
		auto pos = GetPosition();
		startTransform.setOrigin(btVector3(pos.x, pos.y, pos.z));
		startTransform.setRotation(btQuaternion(GetRotation().x, GetRotation().y, GetRotation().z, GetRotation().w));

		auto pGhostObject = bcm->GetGhostObject();
		pGhostObject->setCollisionFlags(pGhostObject->getCollisionFlags() | btCollisionObject::CF_CHARACTER_OBJECT);

		//フィルダーたけリセットの機能の確認ができなかったのでRemoveしてます。
		GetGame()->GetPhysWorldEx()->RemoveCollisionObject(pGhostObject);
		GetGame()->GetPhysWorldEx()->AddCollisionObject(pGhostObject, btBroadphaseProxy::CharacterFilter, btBroadphaseProxy::StaticFilter | btBroadphaseProxy::DefaultFilter);
	}

}

void BarActor::ActorInput(const struct InputState& state)
{
	float rightSpeed = 0.0f;

	rightSpeed += Math::Pi * GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight")* 100.f;

	mMoveComp->SetStrafeSpeed(rightSpeed);

}

void BarActor::OnCollisionEnter(const Collision& other)
{
	Actor::OnCollisionEnter(other);

	printf("BarActor::OnCollisionEnter()\n");
}

void BarActor::OnCollisionStay()
{
	Actor::OnCollisionStay();

	printf("BarActor::OnCollisionStay()\n");
}

void BarActor::OnCollisionExit(const Collision& other)
{
	Actor::OnCollisionExit(other);

	printf("BarActor::OnCollisionExit()\n");
}

void BarActor::UpdatePreActor(float deltaTime)
{
	//Actor::UpdatePreActor(deltaTime);

	//auto pos = GetPosition();
	//if (pos.y < -120.f)
	//{
	//	pos.y = -120.f;
	//	SetPosition(pos);
	//}
	//else if (pos.y > 120.f)
	//{
	//	pos.y = 120.f;
	//	SetPosition(pos);
	//}
}

void BarActor::UpdateActor(float deltaTime)
{
	Actor::UpdateActor(deltaTime);
}