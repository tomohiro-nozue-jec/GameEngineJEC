#include "GameEngineJEC.h"
#include "PlayerActor.h"
#include "PlayerComponent.h"
#include "MyCharacterMoveComponent.h"


//コンストラクタ
PlayerActor::PlayerActor(Game* game, Actor* parent)
	:PawnActor(game, parent)
{
	auto mc = CreateComponent<MeshComponent>();
	mc->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_cube.gpmesh"));
	mc->SetScale(Vector3(50.f, 50.f, 150.f));

	auto pc = CreateComponent<PlayerComponent>();
	auto ac = CreateComponent<ArrowComponent>();

	mpCharMoveComp = CreateComponent<MyCharacterMoveComponent>();

	//プレイヤーが死んだ時
	pc->mRxObservableDead.subscribe(
		[this](int score) {
			if (GetController())
				GetController()->UnPossess();
			printf("Player is Dead\n");
		}
	);
}

//デストラクタ
PlayerActor::~PlayerActor()
{
}

//初回処理
void PlayerActor::StartActor()
{
	Actor::StartActor();
}

//更新後処理
void PlayerActor::UpdateAfterActor(float deltaTime)
{
	Actor::UpdateAfterActor(deltaTime);
}

//他のコライダと接触したときに呼び出される
void PlayerActor::OnCollisionEnter(const Collision& other)
{
	Actor::OnCollisionEnter(other);
}

//他のコライダと接触中のときに呼び出される
void PlayerActor::OnCollisionStay()
{
	Actor::OnCollisionStay();
}

//他のコライダと離れたときに呼び出される
void PlayerActor::OnCollisionExit(const Collision& other)
{
	Actor::OnCollisionExit(other);
}

//他のトリガーコリジョンと接触したときに呼び出される
void PlayerActor::OnTriggerEnter(const Collision& other)
{
	Actor::OnTriggerEnter(other);
}

//他のトリガーコリジョンと接触中のときに呼び出される
void PlayerActor::OnTriggerStay()
{
	Actor::OnTriggerStay();
}

//他のトリガーコリジョンと離れたときに呼び出される
void PlayerActor::OnTriggerExit(const Collision& other)
{
	Actor::OnTriggerExit(other);
}

//他のコライダと接触したときに呼び出される
void PlayerActor::OnCollisionEnter2D(const Collision2D& other)
{
	Actor::OnCollisionEnter2D(other);
}

//他のコライダと接触中のときに呼び出される
void PlayerActor::OnCollisionStay2D()
{
	Actor::OnCollisionStay2D();
}

//他のコライダと離れたときに呼び出される
void PlayerActor::OnCollisionExit2D(const Collision2D& other)
{
	Actor::OnCollisionExit2D(other);
}

//他のトリガーコリジョンと接触したときに呼び出される
void PlayerActor::OnTriggerEnter2D(const Collision2D& other)
{
	Actor::OnTriggerEnter2D(other);
}

//他のトリガーコリジョンと接触中のときに呼び出される
void PlayerActor::OnTriggerStay2D()
{
	Actor::OnTriggerStay2D();
}

//他のトリガーコリジョンと離れたときに呼び出される
void PlayerActor::OnTriggerExit2D(const Collision2D& other)
{
	Actor::OnTriggerExit2D(other);
}

void PlayerActor::SetUpPlayerInputComponent(InputComponent* inputComponent)
{
	inputComponent->BindAxis(
		"MoveForward", [this](float value) {
			AddMovementInput(Vector3::Forward * value);
		}
	);

	inputComponent->BindAxis(
		"MoveRight", [this](float value) {
			AddMovementInput(Vector3::Right * value);
		}
	);

	inputComponent->BindAction(
		"Fire", EPressed, [this](bool state) {
			Attack();
		}
	);

	inputComponent->BindAction(
		"Jump", EPressed, [this](bool state) {
			Jump();
		}
	);

}

void PlayerActor::SetForwardSpeed(const float forwardSpeed)
{
	static_cast<MyCharacterMoveComponent*>(mpCharMoveComp)->SetForwardSpeed(forwardSpeed);
}

void PlayerActor::SetAngularSpeed(const float angularSpeed)
{
	static_cast<MyCharacterMoveComponent*>(mpCharMoveComp)->SetAngularSpeed(angularSpeed);
}

void PlayerActor::Attack()
{
	auto vec = GetForward();
	auto pos = GetPosition();
	{
		auto a = GetGame()->SpawnActor<SphereActor>();
		a->SetName("FireBall");
		auto stk = a->CreateComponent<SelfKillTimerComponent>();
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

void PlayerActor::Jump()
{
	if (OnGround())
	{
		ApplyImpulse(Vector3(0.f, 0.f, 600.f));
	}
}