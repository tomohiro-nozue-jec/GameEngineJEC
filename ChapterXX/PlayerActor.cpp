#include "GameEngineJEC.h"
#include "PlayerActor.h"
#include "PlayerAnimationStateMachine.h"

PlayerActor::PlayerActor(Game* game, Actor* parent)
	:FollowActor(game, parent)
{
	//スケルトンメッシュコンポーネント生成
	mMeshComp = CreateComponent<SkeletalMeshComponent>();

	//スケルトンメッシュコンポーネントの設定
	mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/MobManSkin001.gpmesh"));
	mMeshComp->SetSkeleton(game->GetSkeleton("Assets/MobManSkin001.gpskel"));
	mMeshComp->SetScale(Vector3(100.f, 100.f, 100.f));
	mMeshComp->SetPosition(Vector3(0.0f, 0.0f, -80.0f));
	mMeshComp->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));

	auto cc = CreateRootComponent<CapsuleColliderComponent>();
	cc->InitCollisionObject(Vector3(0, 0, 0), 30, 100);

	mCharMoveComp = CreateComponent<CharacterMoveComponentEx>();
	mCharMoveComp->InitCollisionObject();
	mCharMoveComp->SetGravity(Vector3(0, 0, -980.f));
	mCharMoveComp->SetFallSpeed(100000.f);
	mCharMoveComp->SetRestitution(0.f);

	//アニメーションコントローラーコンポーネントの生成＆設定
	mAnimCtrlComp = CreateComponent<AnimationControllerComponent>();
	mAnimCtrlComp->InitAnimationController(game->GetSkeleton("Assets/MobManSkin001.gpskel"), mMeshComp);
	mAnimCtrlComp->CreateStateMachine<AniamtionIdle>(game->GetAnimation("Assets/MobManSkin002Armature_mixamo.com_Layer0.gpanim"));
	mAnimCtrlComp->CreateStateMachine<AniamtionWalk>(game->GetAnimation("Assets/MobManSkin001Armature_mixamo.com_Layer0.001.gpanim"));
	mAnimCtrlComp->CreateStateMachine<AniamtionRun>(game->GetAnimation("Assets/MobManSkin001Armature_mixamo.com_Layer0.001.gpanim"));
	mAnimCtrlComp->CreateStateMachine<AniamtionBack>(game->GetAnimation("Assets/MobManSkin001Armature_mixamo.com_Layer0.001.gpanim"));
	mAnimCtrlComp->SetParam("Speed", 0.f);
	mAnimCtrlComp->SetParam("IsGround", false);
	mAnimCtrlComp->ChangeState("Idle");

	// Add a component for the mirror camera
	MirrorCamera* mirror = CreateComponent<MirrorCamera>();
	mirror->SnapToIdeal();

	SetName("Player");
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
