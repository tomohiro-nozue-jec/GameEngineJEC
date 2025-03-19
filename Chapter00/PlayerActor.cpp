#include "GameEngineJEC.h"
#include "PlayerActor.h"
#include "PlayerAnimationStateMachine.h"

PlayerActor::PlayerActor(Game* game, Actor* parent)
	:FollowActor(game, parent)
{
	//スケルトンメッシュコンポーネント生成
	mMeshComp = CreateComponent<SkeletalMeshComponent>();

	//スケルトンメッシュコンポーネントの設定
	mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
	mMeshComp->SetSkeleton(game->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
	mMeshComp->SetScale(Vector3(100.f, 100.f, 100.f));
	mMeshComp->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
	mMeshComp->SetPosition(Vector3(0.f, 0.f, -80.f));

	//コリジョン
	auto ccc = CreateRootComponent<CapsuleColliderComponent>();
	ccc->InitCollisionObject(Vector3::Zero, 30.f, 100.f);

	//キャラクターコントローラーコンポーネントの生成＆設定
	mCharMoveComp = CreateComponent<CharacterMoveComponentEx>();
	mCharMoveComp->InitCollisionObject();
	mCharMoveComp->SetGravity(Vector3(0, 0, -980.f));
	mCharMoveComp->SetFallSpeed(100000.f);
	mCharMoveComp->SetRestitution(0.f);

	SetPosition(Vector3(-200.0f, 0.0f, 600.0f));
	GetComponent<CharacterMoveComponentEx>()->ReloadTranslate();

	//アニメーションコントローラーコンポーネントの生成＆設定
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

	// Add a component for the mirror camera
	MirrorCamera* mirror = CreateComponent<MirrorCamera>();
	mirror->SnapToIdeal();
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
