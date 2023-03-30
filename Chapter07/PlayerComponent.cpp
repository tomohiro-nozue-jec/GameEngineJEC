#include "GameEngineJec.h"
#include "PlayerComponent.h"

//コンストラクタ
PlayerComponent::PlayerComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
{
}

//デストラクタ
PlayerComponent::~PlayerComponent()
{
}

//初回処理
void PlayerComponent::Start()
{
}

//更新処理
void PlayerComponent::Update(float deltaTime)
{
	if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Fire") == EPressed)
	{
		auto vec = GetOwner()->GetForward();
		auto pos = GetOwner()->GetPosition();
		{
			auto a = GetOwner()->GetGame()->SpawnActor<SphereActor>();
			a->SetName("FireBall");
			//auto stk = a->CreateComponent<SelfKillTimerComponent>();
			a->SetPosition(pos + vec * 100.f);
			a->SetScale(50.f);
			auto scm = a->CreateComponent<SphereColliderComponent>();
			scm->InitCollisionObject(Vector3::Zero, 25.f);
			scm->SetFriction(0.9f);
			auto rb = a->CreateComponent<RigidBodyComponent>();

			// 加速度　ｘ　重さ　ｘ　60フレーム（60:１フレームだけしか力を加えないから）
			//rb->ApplyForce(vec * 1000.f * 10 * 60.f); 
			rb->SetLinearVelocity(vec * 1000.f);

			rb->SetGravity(Vector3::Zero);
		}
	}

	auto foward = GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveFoward");
	auto right = GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight");
	auto pos = GetOwner()->GetPosition();
	pos += Vector3(foward, right, 0.f) * 300.f * deltaTime;
	GetOwner()->SetPosition(pos);
}

//更新後処理
void PlayerComponent::UpdateAfter(float deltaTime)
{
}

//インプット情報
void PlayerComponent::ProcessInput(const InputState& state)
{
}

//ワールド行列更新時に呼ばれる
void PlayerComponent::OnUpdateWorldTransform()
{
}

//他の コライダ と接触したときに呼び出される
void PlayerComponent::OnCollisionEnter(const Collision& other)
{
}

//他の コライダ と接触中のときに呼び出される
void PlayerComponent::OnCollisionStay()
{
}

//他の コライダ と離れたときに呼び出される
void PlayerComponent::OnCollisionExit(const Collision& other)
{
}

//他の トリガーコリジョン と接触したときに呼び出される
void PlayerComponent::OnTriggerEnter(const Collision& other)
{
}

//他の トリガーコリジョン と接触中のときに呼び出される
void PlayerComponent::OnTriggerStay()
{
}

//他の トリガーコリジョン と離れたときに呼び出される
void PlayerComponent::OnTriggerExit(const Collision& other)
{
}
