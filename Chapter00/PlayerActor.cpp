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
	SetPosition(Vector3(-200.0f, 0.0f, 600.0f));

	//キャラクターコントローラーコンポーネントの生成＆設定
	mCharaCtrlComp = CreateComponent<CharacterControllerComponent>();
	mCharaCtrlComp->InitCollisionObject(Vector3(0, 0, 80), 30, 100);
	mCharaCtrlComp->SetGravity(Vector3(0, 0, -980.f));
	mCharaCtrlComp->SetFallSpeed(100000.f);
	mCharaCtrlComp->SetRestitution(0.f);

	//アニメーションコントローラーコンポーネントの生成＆設定
	mAnimCtrComp = CreateComponent<AnimationControllerComponent>();
	mAnimCtrComp->InitAnimationController(game->GetSkeleton("Assets/MobManSkin001.gpskel"), mMeshComp);
	mAnimCtrComp->RegisterState(new AniamtionIdle(mAnimCtrComp, game->GetAnimation("Assets/ch_w001_ver04_idleArmature_mixamo.com_Layer0.001.gpanim"), this));
	mAnimCtrComp->RegisterState(new AniamtionWalk(mAnimCtrComp, game->GetAnimation("Assets/ch_w001_ver04_WalkArmature_mixamo.com_Layer0.009.gpanim"), this));
	mAnimCtrComp->RegisterState(new AniamtionRun(mAnimCtrComp, game->GetAnimation("Assets/ch_w001_ver04_runArmature_mixamo.com_Layer0.gpanim"), this));
	mAnimCtrComp->RegisterState(new AniamtionBack(mAnimCtrComp, game->GetAnimation("Assets/ch_w001_ver04_runBackArmature_mixamo.com_Layer0.010.gpanim"), this));
	mAnimCtrComp->RegisterState(new AniamtionJumpUp(mAnimCtrComp, game->GetAnimation("Assets/ch_w001_ver04_JumpUpArmature_mixamo.com_Layer0.001.gpanim"), this));
	mAnimCtrComp->RegisterState(new AniamtionJumpDown(mAnimCtrComp, game->GetAnimation("Assets/ch_w001_ver04_JumpDownArmature_mixamo.com_Layer0.003.gpanim"), this));
	mAnimCtrComp->SetParam("Speed", 0.f);
	mAnimCtrComp->SetParam("IsGround", false);
	mAnimCtrComp->ChangeState("Idle");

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