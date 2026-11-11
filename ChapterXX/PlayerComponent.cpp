#include "GameEngineJec.h"
#include "PlayerComponent.h"

//コンストラクタ
PlayerComponent::PlayerComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
	, mpCharMoveComp(nullptr)
	, mpAnimCtrComp(nullptr)
{
}

//デストラクタ
PlayerComponent::~PlayerComponent()
{
}

//初回処理
void PlayerComponent::Start()
{
	mpCharMoveComp = GetOwner()->GetComponent<CharacterMoveComponent>();
	mpAnimCtrComp = GetOwner()->GetComponent<AnimationControllerComponent>();
}

//更新処理
void PlayerComponent::Update(float deltaTime)
{
	if (mpCharMoveComp)
	{
		// 前進
		float forwardSpeed = 400.0f * GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveForward");
		auto dir = GetOwner()->GetForward() * forwardSpeed * deltaTime;
		mpCharMoveComp->SetWalkDirection(dir);

		// 旋回
		float angularSpeed = Math::ToRadians(90.f*GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight"));
		if (!mpCharMoveComp->OnGround()) { angularSpeed *= 0.25f; }
		mpCharMoveComp->SetAngularVelocity(Vector3(0, 0, angularSpeed));

		// ジャンプ
		if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Jump")
			== EPressed && mpCharMoveComp->OnGround())
		{
			mpCharMoveComp->ApplyImpulse(Vector3(0.f, 0.f, 600.f));
		}

		if (mpAnimCtrComp)
		{
			//アニメーションコントローラ用のパラメータ設定
			mpAnimCtrComp->SetParam("Speed", forwardSpeed);
			mpAnimCtrComp->SetParam("IsGroudn", mpCharMoveComp->OnGround());
		}

		if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Fire") == EHeld)
		{
			auto vec = GetOwner()->GetForward();
			auto pos = GetOwner()->GetPosition();
			{
				auto a = GetOwner()->GetGame()->SpawnActor<SphereActor>();
				a->SetPosition(pos + vec * 100.f);
				a->InitObject(25.f);
				auto stk = a->CreateComponent<SelfKillTimerComponent>();
				auto scm = a->CreateComponent<SphereColliderComponent>();
				scm->InitCollisionObject(Vector3::Zero, 25.f);
				scm->SetFriction(0.9f);
				auto rb = a->CreateComponent<RigidBodyComponent>();

				auto vel = mpCharMoveComp->GetLinearVelocity();
				rb->SetLinearVelocity(vel);
				rb->ApplyForce(vec * 1000000.f);
			}
		}
	}
}

//更新後処理
void PlayerComponent::UpdateAfter(float deltaTime)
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
