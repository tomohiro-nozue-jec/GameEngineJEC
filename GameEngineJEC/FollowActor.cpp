// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "FollowActor.h"
#include "Mesh.h"
#include "Skeleton.h"
#include "Animation.h"
#include "SkeletalMeshComponent.h"
#include "Game.h"
#include "Renderer.h"
#include "FollowCamera.h"
#include "MirrorCamera.h"
#include "InputSystem.h"
#if 0
#include "MoveComponent.h"
#else
#include "btBulletDynamicsCommon.h"
#include "BulletCollision\CollisionDispatch\btGhostObject.h"
#include "BulletDynamics\Character\btKinematicCharacterController.h"
#include "CharacterControllerComponent.h"
#endif

FollowActor::FollowActor(Game* game)
	:Actor(game)
	,mMoving(false)
{
	mMeshComp = new SkeletalMeshComponent(this);
#if 0
	mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/CatWarrior.gpmesh"));
	mMeshComp->SetSkeleton(game->GetSkeleton("Assets/CatWarrior.gpskel"));
	mMeshComp->PlayAnimation(game->GetAnimation("Assets/CatActionIdle.gpanim"));
#else
	mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/MobManSkin001.gpmesh"));
	mMeshComp->SetSkeleton(game->GetSkeleton("Assets/MobManSkin001.gpskel"));
	mMeshComp->PlayAnimation(game->GetAnimation("Assets/MobManSkin002Armature_mixamo.com_Layer0.gpanim"));
	mMeshComp->SetScale(Vector3(100.f, 100.f, 100.f));
	mMeshComp->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
#endif
	SetPosition(Vector3(-200.0f, 0.0f, 600.0f));

#if 0 
	mMoveComp = new MoveComponent(this);
#else
	mCharaCntrlComp= new CharacterControllerComponent(this, false);
	mCharaCntrlComp->SetCollisionObject(Vector3(0, 0, 80), 30, 100);

	auto cc = mCharaCntrlComp->GetBtCharacterController();
	if (cc) {
		cc->setGravity(btVector3(0, 0, -980.f));
		cc->setFallSpeed(1000.f);
	}

#endif

	mCameraComp = new FollowCamera(this);
	mCameraComp->SnapToIdeal();

	// Add a component for the mirror camera
	MirrorCamera* mirror = new MirrorCamera(this);
	mirror->SnapToIdeal();

}

void FollowActor::ActorInput(const struct InputState& state)
{
	float forwardSpeed = 0.0f;
	float angularSpeed = 0.0f;
	// wasd movement
#if 0
	if (state.Keyboard.GetKeyState(SDL_SCANCODE_W))
	{
		forwardSpeed += 400.0f;
	}
	if (state.Keyboard.GetKeyState(SDL_SCANCODE_S))
	{
		forwardSpeed -= 400.0f;
	}
	if (state.Keyboard.GetKeyState(SDL_SCANCODE_A))
	{
		angularSpeed -= Math::Pi;
	}
	if (state.Keyboard.GetKeyState(SDL_SCANCODE_D))
	{
		angularSpeed += Math::Pi;
	}
#else
	forwardSpeed += 400.0f * GetGame()->GetInputSystem()->GetAxisMapingValue("MoveFoward");
	angularSpeed += Math::Pi * GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight");
#endif

	// Did we just start moving?
	if (!mMoving && !Math::NearZero(forwardSpeed))
	{
		mMoving = true;
		mMeshComp->PlayAnimation(GetGame()->GetAnimation("Assets/MobManSkin001Armature_mixamo.com_Layer0.001.gpanim"), 1.5f);

	}
	// Or did we just stop moving?
	else if (mMoving && Math::NearZero(forwardSpeed))
	{
		mMoving = false;
		mMeshComp->PlayAnimation(GetGame()->GetAnimation("Assets/MobManSkin002Armature_mixamo.com_Layer0.gpanim"));
	}

#if 0
	mMoveComp->SetForwardSpeed(forwardSpeed);
	mMoveComp->SetAngularSpeed(angularSpeed);
#else
	{
		auto cc = mCharaCntrlComp->GetBtCharacterController();
		if (cc) {
			cc->setAngularVelocity(btVector3(0, 0, btScalar(angularSpeed)));

			// 計算は 1/120　秒で ※これ、Bullet側でどうにかする予定。CharacterControllerのバグ？
			auto dir = GetForward() * forwardSpeed * (1 / 120.f);
			cc->setWalkDirection(btVector3(btScalar(dir.x), btScalar(dir.y), btScalar(dir.z)));
		}
	}
#endif
}

void FollowActor::SetVisible(bool visible)
{
	mMeshComp->SetVisible(visible);
}

void FollowActor::OnCollisionEnter(const Collision& other)
{
	printf("FollowActor::OnCollisionEnter()\n");
}

void FollowActor::OnCollisionStay()
{
	//printf("FollowActor::OnCollisionStay()\n");
}
void FollowActor::OnCollisionExit(const Collision& other)
{
	printf("FollowActor::OnCollisionExit()\n");
}
