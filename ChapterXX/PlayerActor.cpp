#include "GameEngineJEC.h"
#include "PlayerActor.h"
#include "PlayerAnimationStateMachine.h"

#include "BulletCollision\CollisionDispatch\btGhostObject.h"
#include "BulletDynamics\Character\btKinematicCharacterController.h"


PlayerActor::PlayerActor(Game* game, Actor* parent)
	:FollowActor(game, parent)
{
	//スケルトンメッシュコンポーネント生成
	mMeshComp = CreateComponent<SkeletalMeshComponent>();

	//スケルトンメッシュコンポーネントの設定
	mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/MobManSkin001.gpmesh"));
	mMeshComp->SetSkeleton(game->GetSkeleton("Assets/MobManSkin001.gpskel"));
	mMeshComp->SetScale(Vector3(100.f, 100.f, 100.f));
	mMeshComp->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
	SetPosition(Vector3(0.0f, 0.0f, 0.0f));

	//キャラクターコントローラーコンポーネントの生成＆設定
	mCharaCntrlComp = CreateComponent<CharacterControllerComponent>();
	mCharaCntrlComp->InitCollisionObject(Vector3(0, 0, 80), 30, 100);
	mCharaCntrlComp->SetGravity(Vector3(0, 0, -980.f));
	mCharaCntrlComp->SetFallSpeed(100000.f);
	mCharaCntrlComp->SetRestitution(0.f);

	//アニメーションコントローラーコンポーネントの生成＆設定
	mAnimCtrComp = CreateComponent<AnimationControllerComponent>();
	mAnimCtrComp->InitAnimationController(game->GetSkeleton("Assets/MobManSkin001.gpskel"), mMeshComp);
	mAnimCtrComp->RegisterState(new AniamtionIdle(mAnimCtrComp, game->GetAnimation("Assets/MobManSkin002Armature_mixamo.com_Layer0.gpanim"), this));
	mAnimCtrComp->RegisterState(new AniamtionWalk(mAnimCtrComp, game->GetAnimation("Assets/MobManSkin001Armature_mixamo.com_Layer0.001.gpanim"), this));
	mAnimCtrComp->RegisterState(new AniamtionRun(mAnimCtrComp, game->GetAnimation("Assets/MobManSkin001Armature_mixamo.com_Layer0.001.gpanim"), this));
	mAnimCtrComp->RegisterState(new AniamtionBack(mAnimCtrComp, game->GetAnimation("Assets/MobManSkin001Armature_mixamo.com_Layer0.001.gpanim"), this));
	mAnimCtrComp->SetParam("Speed", 0.f);
	mAnimCtrComp->SetParam("IsGround", false);
	mAnimCtrComp->ChangeState("Idle");

	// Add a component for the mirror camera
	MirrorCamera* mirror = CreateComponent<MirrorCamera>();
	mirror->SnapToIdeal();

	SetName("Player");
}

void PlayerActor::ActorInput(const struct InputState& state)
{
	FollowActor::ActorInput(state);

	// 前進
	// ※計算は 1/120　秒で ※これ、Bullet側でどうにかする予定。CharacterControllerのバグ？
	float forwardSpeed = 400.0f * GetGame()->GetInputSystem()->GetAxisMapingValue("MoveFoward");
	auto dir = GetForward() * forwardSpeed * (1 / 120.f);
	mCharaCntrlComp->SetWalkDirection(dir);

	// 旋回
	float angularSpeed = Math::Pi * GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight");
	if (!mCharaCntrlComp->OnGround()) { angularSpeed *= 0.25f;}
	mCharaCntrlComp->SetAngularVelocity(Vector3(0, 0, angularSpeed));

	// ジャンプ
	if (GetGame()->GetInputSystem()->GetActionMapingState("Jump")
		== EPressed && mCharaCntrlComp->OnGround())
	{
		mCharaCntrlComp->ApplyImpulse(Vector3(0.f, 0.f, 600.f));
	}

	//アニメーションコントローラ用のパラメータ設定
	mAnimCtrComp->SetParam("Speed", forwardSpeed);
	mAnimCtrComp->SetParam("IsGroudn", mCharaCntrlComp->OnGround());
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
			auto a = GetGame()->SpawnActor<SphereActor>();
			auto stk = a->CreateComponent<SelfKillTimerComponent>();
			a->SetPosition(pos + vec * 100.f);
			a->SetScale(50.f);
			auto scm = a->CreateComponent<SphereColliderComponent>();
			scm->InitCollisionObject(Vector3::Zero, 25.f);
			scm->SetFriction(0.9f);
			auto rb = a->CreateComponent<RigidBodyComponent>();

			auto vel = mCharaCntrlComp->GetLinearVelocity();
			rb->SetLinearVelocity(vel);
			rb->ApplyForce(vec * 1000000.f);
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
