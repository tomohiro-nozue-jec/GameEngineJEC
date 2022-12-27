// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro.Nozue
// Copyright (C) 2022 Tomohiro.Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "GameEngineJEC.h"
#include "PlayerActor.h"
#include "BulletCollision\CollisionDispatch\btGhostObject.h"

#include "AnimationControllerComponent.h"
#include "PlayerAnimationStateMachine.h"


PlayerActor::PlayerActor(Game* game, Actor* parent)
	:FollowActor(game, parent)
{
	//スケルトンメッシュコンポーネント生成
	mMeshComp = new SkeletalMeshComponent(this);

	//スケルトンメッシュコンポーネントの設定
	mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/MobManSkin001.gpmesh"));
	mMeshComp->SetSkeleton(game->GetSkeleton("Assets/MobManSkin001.gpskel"));
	mMeshComp->SetScale(Vector3(100.f, 100.f, 100.f));
	mMeshComp->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
	SetPosition(Vector3(0.0f, 0.0f, 0.0f));

	//キャラクターコントローラーコンポーネントの生成＆設定
	mCharaCntrlComp = new CharacterControllerComponent(this, false);
	mCharaCntrlComp->InitCollisionObject(Vector3(0, 0, 80), 30, 100);
	auto cc = mCharaCntrlComp->GetBtCharacterController();
	if (cc) {
		cc->setGravity(btVector3(0, 0, -980.f));
		cc->setFallSpeed(100000.f);
		cc->getGhostObject()->setRestitution(0.f);
	}

	//アニメーションコントローラーコンポーネントの生成＆設定
	mAnimCtrComp = new AnimationControllerComponent(this, 10, game->GetSkeleton("Assets/MobManSkin001.gpskel"), mMeshComp);
	mAnimCtrComp->RegisterState(new AniamtionIdle(mAnimCtrComp, game->GetAnimation("Assets/MobManSkin002Armature_mixamo.com_Layer0.gpanim"), this));
	mAnimCtrComp->RegisterState(new AniamtionWalk(mAnimCtrComp, game->GetAnimation("Assets/MobManSkin001Armature_mixamo.com_Layer0.001.gpanim"), this));
	mAnimCtrComp->RegisterState(new AniamtionRun(mAnimCtrComp, game->GetAnimation("Assets/MobManSkin001Armature_mixamo.com_Layer0.001.gpanim"), this));
	mAnimCtrComp->RegisterState(new AniamtionBack(mAnimCtrComp, game->GetAnimation("Assets/MobManSkin001Armature_mixamo.com_Layer0.001.gpanim"), this));
	mAnimCtrComp->SetParam("Speed", 0.f);
	mAnimCtrComp->SetParam("IsGround", false);
	mAnimCtrComp->ChangeState("Idle");

	// Add a component for the mirror camera
	MirrorCamera* mirror = new MirrorCamera(this);
	mirror->SnapToIdeal();

	SetName("Player");
}

void PlayerActor::ActorInput(const struct InputState& state)
{
	FollowActor::ActorInput(state);

	//バレットのキャラクターコントローラー取得
	auto cc = mCharaCntrlComp->GetBtCharacterController();
	if(cc) { assert("cc is null.");}

	// 前進
	// ※計算は 1/120　秒で ※これ、Bullet側でどうにかする予定。CharacterControllerのバグ？
	float forwardSpeed = 400.0f * GetGame()->GetInputSystem()->GetAxisMapingValue("MoveFoward");
	auto dir = GetForward() * forwardSpeed * (1 / 120.f);
	cc->setWalkDirection(btVector3(btScalar(dir.x), btScalar(dir.y), btScalar(dir.z)));

	// 旋回
	float angularSpeed = Math::Pi * GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight");
	if (cc->onGround()==false) { angularSpeed *= 0.25f;}
	cc->setAngularVelocity(btVector3(0, 0, btScalar(angularSpeed)));

	// ジャンプ
	if (GetGame()->GetInputSystem()->GetActionMapingState("Jump")
		== EPressed && cc->onGround())
	{
		cc->applyImpulse(btVector3(0.f, 0.f, 600.f));
	}

	//アニメーションコントローラ用のパラメータ設定
	mAnimCtrComp->SetParam("Speed", forwardSpeed);
	mAnimCtrComp->SetParam("IsGroudn", cc->onGround());
}

void PlayerActor::UpdateActor(float deltaTime) 
{
	FollowActor::UpdateActor(deltaTime);

	if (GetGame()->GetInputSystem()->GetActionMapingState("Fire") == EHeld)
	{
		auto vec = GetForward();
		auto pos = GetPosition();
		pos.z += 100.f;
		{
			auto a = new SphereActor(GetGame());
			auto stk = new SelfKillTimerScriptComponent(a);
			a->SetPosition(pos + vec * 100.f);
			a->SetScale(50.f);
			auto scm = new SphereColliderComponent(a, false);
			scm->InitCollisionObject(Vector3::Zero, 25.f);
			scm->SetFriction(0.9f);
			auto rb = new RigidBodyComponent(a);
			rb->InitRigitBody();
			rb->ApplyForce(vec * 10.f, Vector3::Zero);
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
}

void PlayerActor::OnCollisionStay()
{
	FollowActor::OnCollisionStay();
}
void PlayerActor::OnCollisionExit(const Collision& other)
{
	FollowActor::OnCollisionExit(other);
}
