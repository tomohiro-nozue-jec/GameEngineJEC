#include "GameEngineJEC.h"
#include "EnemyActor.h"
#include "EnemyComponent.h"


//コンストラクタ
EnemyActor::EnemyActor(Game* game, Actor* parent)
	:PawnActor(game, parent)
	, mForwardSpeed(0.f)
	, mAngularSpeed(0.f)
{
	SetName("Enemy");

	auto ccc = CreateRootComponent<CapsuleColliderComponent>();
	ccc->InitCollisionObject(Vector3::Zero, 50.f, 100.f);

	InitCollisionObject();
	SetGravity(Vector3(0, 0, -980.f));
	SetFallSpeed(10000.f);
	SetRestitution(0.f);
	SetForwardSpeed(100.f);
	SetAngularSpeed(90.f);

	auto mc = CreateComponent<MeshComponent>();
	mc->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_cube.gpmesh"));
	mc->SetScale(Vector3(50.f, 50.f, 150.f));

	auto ec = CreateComponent<EnemyComponent>();
	auto ac = CreateComponent<ArrowComponent>();

	//エネミーが死んだ時にスコア加算を登録
	ec->mRxObservableDead.subscribe(
		[this](int score) {
			static_cast<GameMain *>(GetGame())->AddScore(score);

			if (GetController())
				GetController()->SetState(Actor::EDead);
		}
	);
}

//デストラクタ
EnemyActor::~EnemyActor()
{
}

//初回処理
void EnemyActor::StartActor()
{
	Actor::StartActor();
}

//更新後処理
void EnemyActor::UpdateAfterActor(float deltaTime)
{
	Actor::UpdateAfterActor(deltaTime);
}

//他のコライダと接触したときに呼び出される
void EnemyActor::OnCollisionEnter(const Collision &other)
{
	Actor::OnCollisionEnter(other);
}

//他のコライダと接触中のときに呼び出される
void EnemyActor::OnCollisionStay()
{
	Actor::OnCollisionStay();
}

//他のコライダと離れたときに呼び出される
void EnemyActor::OnCollisionExit(const Collision &other)
{
	Actor::OnCollisionExit(other);
}

//他のトリガーコリジョンと接触したときに呼び出される
void EnemyActor::OnTriggerEnter(const Collision &other)
{
	Actor::OnTriggerEnter(other);
}

//他のトリガーコリジョンと接触中のときに呼び出される
void EnemyActor::OnTriggerStay()
{
	Actor::OnTriggerStay();
}

//他のトリガーコリジョンと離れたときに呼び出される
void EnemyActor::OnTriggerExit(const Collision &other)
{
	Actor::OnTriggerExit(other);
}

//他のコライダと接触したときに呼び出される
void EnemyActor::OnCollisionEnter2D(const Collision2D &other)
{
	Actor::OnCollisionEnter2D(other);
}

//他のコライダと接触中のときに呼び出される
void EnemyActor::OnCollisionStay2D()
{
	Actor::OnCollisionStay2D();
}

//他のコライダと離れたときに呼び出される
void EnemyActor::OnCollisionExit2D(const Collision2D &other)
{
	Actor::OnCollisionExit2D(other);
}

//他のトリガーコリジョンと接触したときに呼び出される
void EnemyActor::OnTriggerEnter2D(const Collision2D &other)
{
	Actor::OnTriggerEnter2D(other);
}

//他のトリガーコリジョンと接触中のときに呼び出される
void EnemyActor::OnTriggerStay2D()
{
	Actor::OnTriggerStay2D();
}

//他のトリガーコリジョンと離れたときに呼び出される
void EnemyActor::OnTriggerExit2D(const Collision2D &other)
{
	Actor::OnTriggerExit2D(other);
}

void EnemyActor::MoveForward(float forwad)
{
	float forwardSpeed = mForwardSpeed * forwad;
	auto dir = GetForward() * forwardSpeed * GetGame()->GetDeltaTime();
	SetWalkDirection(dir);
}

void EnemyActor::MoveRight(float right)
{
	float angle = mAngularSpeed * GetGame()->GetDeltaTime() * right;
	if (!(OnGround())) { angle *= 0.25f; }
	SetAngularVelocity(Vector3(0, 0, angle));
}

void EnemyActor::Attack()
{
	auto vec = GetForward();
	auto pos = GetPosition();
	{
		auto a = GetGame()->SpawnActor<SphereActor>();
		a->SetName("EnemyFireBall");
		auto stk = a->CreateComponent<SelfKillTimerComponent>();
		a->SetPosition(pos + vec * 40.f);
		a->InitObject(10.f);
		auto scm = a->CreateComponent<SphereColliderComponent>();
		scm->InitCollisionObject(Vector3::Zero, 10.f);
		scm->SetFriction(0.9f);
		auto rb = a->CreateComponent<RigidBodyComponent>();
		rb->SetLinearVelocity(vec * 200.f);
		rb->SetGravity(Vector3::Zero);
	}
}

