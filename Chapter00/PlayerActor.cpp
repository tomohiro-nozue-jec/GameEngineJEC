// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro.Nozue
// Copyright (C) 2022 Tomohiro.Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "GameEngineJEC.h"
#include "PlayerActor.h"

PlayerActor::PlayerActor(Game* game, Actor* parent)
	:FollowActor(game, parent)
	,mMoving(false)
{
	mMeshComp = new SkeletalMeshComponent(this);
	mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/MobManSkin001.gpmesh"));
	mMeshComp->SetSkeleton(game->GetSkeleton("Assets/MobManSkin001.gpskel"));
	mMeshComp->PlayAnimation(game->GetAnimation("Assets/MobManSkin002Armature_mixamo.com_Layer0.gpanim"));
	game->GetAnimation("Assets/MobManSkin001Armature_mixamo.com_Layer0.001.gpanim");
	mMeshComp->SetScale(Vector3(100.f, 100.f, 100.f));
	mMeshComp->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
	SetPosition(Vector3(-200.0f, 0.0f, 600.0f));

	mCharaCntrlComp= new CharacterControllerComponent(this, false);
	mCharaCntrlComp->InitCollisionObject(Vector3(0, 0, 80), 30, 100);

	auto cc = mCharaCntrlComp->GetBtCharacterController();
	if (cc) {
		cc->setGravity(btVector3(0, 0, -980.f));
		cc->setFallSpeed(1000.f);
	}

	// Add a component for the mirror camera
	MirrorCamera* mirror = new MirrorCamera(this);
	mirror->SnapToIdeal();
}

void PlayerActor::ActorInput(const struct InputState& state)
{
	FollowActor::ActorInput(state);

	float forwardSpeed = 0.0f;
	float angularSpeed = 0.0f;
	forwardSpeed += 400.0f * GetGame()->GetInputSystem()->GetAxisMapingValue("MoveFoward");
	angularSpeed += Math::Pi * GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight");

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

	{
		auto cc = mCharaCntrlComp->GetBtCharacterController();
		if (cc) {
			cc->setAngularVelocity(btVector3(0, 0, btScalar(angularSpeed)));

			// 計算は 1/120　秒で ※これ、Bullet側でどうにかする予定。CharacterControllerのバグ？
			auto dir = GetForward() * forwardSpeed * (1 / 120.f);
			cc->setWalkDirection(btVector3(btScalar(dir.x), btScalar(dir.y), btScalar(dir.z)));
		}
	}
}

void PlayerActor::SetVisible(bool visible)
{
	mMeshComp->SetVisible(visible);
}

void PlayerActor::OnCollisionEnter(const Collision& other)
{
	FollowActor::OnCollisionEnter(other);

	printf("FollowActor::OnCollisionEnter()\n");
}

void PlayerActor::OnCollisionStay()
{
	FollowActor::OnCollisionStay();

	//printf("FollowActor::OnCollisionStay()\n");
}
void PlayerActor::OnCollisionExit(const Collision& other)
{
	FollowActor::OnCollisionExit(other);

	printf("FollowActor::OnCollisionExit()\n");
}