#include "GameEngineJEC.h"
#include "PlayerActor.h"
#include "PlayerAnimationStateMachine.h"
#include "PlayerAttributeSet.h"

PlayerActor::PlayerActor(Game* game, Actor* parent)
	:Actor(game, parent)
{
	SetPosition(Vector3(-200.0f, 0.0f, 600.0f));

	// スケルトンメッシュ
	mMeshComp = CreateComponent<SkeletalMeshComponent>();
	mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
	mMeshComp->SetSkeleton(game->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
	mMeshComp->SetScale(Vector3(100.f, 100.f, 100.f));
	mMeshComp->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
	mMeshComp->SetPosition(Vector3(0.f, 0.f, -80.f));

	// コリジョン
	auto ccc = CreateComponent<CapsuleColliderComponent>();
	ccc->InitCollisionObject(Vector3::Zero, 30.f, 100.f);

	// キャラクターコントローラー
	mCharMoveComp = CreateComponent<CharacterMoveComponent>();
	mCharMoveComp->InitCollisionObject();
	mCharMoveComp->SetGravity(Vector3(0, 0, -980.f));
	mCharMoveComp->SetFallSpeed(100000.f);
	mCharMoveComp->SetRestitution(0.f);

	// アニメーションコントローラ
	mAnimCtrlComp = CreateComponent<AnimationControllerComponent>();
	mAnimCtrlComp->InitAnimationController(game->GetSkeleton("Assets/MobManSkin001.gpskel"), mMeshComp);
	mAnimCtrlComp->CreateStateMachine<AniamtionIdle>(game->GetAnimation("Assets/ch_w001_ver04_idleArmature_mixamo.com_Layer0.001.gpanim"));
	mAnimCtrlComp->CreateStateMachine<AniamtionWalk>(game->GetAnimation("Assets/ch_w001_ver04_WalkArmature_mixamo.com_Layer0.009.gpanim"));
	mAnimCtrlComp->CreateStateMachine<AniamtionRun>(game->GetAnimation("Assets/ch_w001_ver04_runArmature_mixamo.com_Layer0.gpanim"));
	mAnimCtrlComp->CreateStateMachine<AniamtionBack>(game->GetAnimation("Assets/ch_w001_ver04_runBackArmature_mixamo.com_Layer0.010.gpanim"));
	mAnimCtrlComp->CreateStateMachine<AniamtionJumpUp>(game->GetAnimation("Assets/ch_w001_ver04_JumpUpArmature_mixamo.com_Layer0.001.gpanim"));
	mAnimCtrlComp->CreateStateMachine<AniamtionJumpDown>(game->GetAnimation("Assets/ch_w001_ver04_JumpDownArmature_mixamo.com_Layer0.003.gpanim"));
	mAnimCtrlComp->SetParam("Speed", 0.f);
	mAnimCtrlComp->SetParam("IsGround", false);
	mAnimCtrlComp->ChangeState("Idle");

	// カメラ
	auto sa = this->CreateComponent<SpringArmComponent>();
	sa->SetPosition(Vector3(0.f, 0.f, 100.f));
	sa->SetRotation(Quaternion(Vector3::UnitY, Math::ToRadians(15.f)));
	sa->SetArmLength(300.f);
	// 横追従を速くする
	sa->SetSpringConstantHorizontal(220.f);
	sa->SetSpringConstantVertical(64.f);
	this->CreateComponent<CameraComponent>(100, sa->GetArmEndComponent());

    // Ability System + Attribute Set (fixed fields)
    auto* asc = CreateComponent<AbilitySystemComponent>();
    asc->SetExternalAttributeSet(&mAttributeSet);;
}

void PlayerActor::SetVisible(bool visible)
{
	mMeshComp->SetVisible(visible);
}

void PlayerActor::OnCollisionEnter(const Collision& other)
{
	Actor::OnCollisionEnter(other);

	printf("FollowActor::OnCollisionEnter()\n");
}

void PlayerActor::OnCollisionStay()
{
	Actor::OnCollisionStay();

	//printf("FollowActor::OnCollisionStay()\n");
}
void PlayerActor::OnCollisionExit(const Collision& other)
{
	Actor::OnCollisionExit(other);

	printf("FollowActor::OnCollisionExit()\n");
}
