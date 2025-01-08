#include "PlayerControllerActor.h"
#include "Game.h"
#include "InputSystem.h"
#include "PawnActor.h"
#include "InputComponent.h"

#include "SphereActor.h"
#include "SphereColliderComponent.h"
#include "RigidBodyComponent.h"


//コンストラクタ
PlayerControllerActor::PlayerControllerActor(Game* game, Actor* parent)
	:ControllerActor(game, parent)
	, mForwardSpeed(0.f)
	, mAngularSpeed(0.f)
	, mpInputCom(nullptr)
{
	mpInputCom = CreateComponent<InputComponent>();
}

//デストラクタ
PlayerControllerActor::~PlayerControllerActor()
{
}

void PlayerControllerActor::StartActor()
{
	ControllerActor::StartActor();

	mpInputCom->BindAxis(
		"MoveForward", [this](float value) {
			if (!mpControlledPawn) return;

			float forwardSpeed = mForwardSpeed * value;
			auto dir = mpControlledPawn->GetForward() * forwardSpeed * GetGame()->GetDeltaTime();
			mpControlledPawn->SetWalkDirection(dir);
		}
	);

	mpInputCom->BindAxis(
		"MoveRight", [this](float value) {
			if (!mpControlledPawn) return;

			float angle = mAngularSpeed * GetGame()->GetDeltaTime() * Math::Pi * value;
			if (!(mpControlledPawn->OnGround())) { angle *= 0.25f; }
			mpControlledPawn->SetAngularVelocity(Vector3(0, 0, angle));
		}
	);

	mpInputCom->BindAction(
		"Fire", [this](bool state) {
			if (!mpControlledPawn) return;

			auto vec = mpControlledPawn->GetForward();
			auto pos = mpControlledPawn->GetPosition();
			{
				auto a = GetGame()->SpawnActor<SphereActor>();
				a->SetName("FireBall");
				a->SetPosition(pos + vec * 100.f);
				a->InitObject(25.f);
				auto scm = a->CreateComponent<SphereColliderComponent>();
				scm->InitCollisionObject(Vector3::Zero, 25.f);
				scm->SetFriction(0.9f);
				auto rb = a->CreateComponent<RigidBodyComponent>();
				rb->SetLinearVelocity(vec * 1000.f);
				rb->SetGravity(Vector3::Zero);
			}
		}
	);

	mpInputCom->BindAction(
		"Jump", [this](bool state) {
			if (mpControlledPawn->OnGround())
			{
				mpControlledPawn->ApplyImpulse(Vector3(0.f, 0.f, 600.f));
			}
		}
	);
}

//更新後処理
void PlayerControllerActor::UpdateActor(float deltaTime)
{
	ControllerActor::UpdateActor(deltaTime);
}