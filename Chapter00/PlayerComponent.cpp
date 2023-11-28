#include "GameEngineJec.h"
#include "PlayerComponent.h"

//コンストラクタ
PlayerComponent::PlayerComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
	, mpCharaCtrlComp(nullptr)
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
	mpCharaCtrlComp = GetOwner()->GetComponent<CharacterControllerComponent>();
	mpAnimCtrComp = GetOwner()->GetComponent<AnimationControllerComponent>();
}

//更新処理
void PlayerComponent::Update(float deltaTime)
{
	if (mpCharaCtrlComp)
	{
		// 前進
		float forwardSpeed = 400.0f * GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveForward");
		auto dir = GetOwner()->GetForward() * forwardSpeed * deltaTime;
		mpCharaCtrlComp->SetWalkDirection(dir);

		// 旋回
		float angularSpeed = Math::Pi * GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight");
		if (!mpCharaCtrlComp->OnGround()) { angularSpeed *= 0.25f; }
		mpCharaCtrlComp->SetAngularVelocity(Vector3(0, 0, angularSpeed));

		// ジャンプ
		if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Jump")
			== EPressed && mpCharaCtrlComp->OnGround())
		{
			mpCharaCtrlComp->ApplyImpulse(Vector3(0.f, 0.f, 600.f));

		}

		if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Fire")
			== EPressed)
		{
			auto from = mOwner->GetPosition();
			from.z += 50.f;
			auto to = from + mOwner->GetForward() * 100.f;
			mOwner->GetGame()->GetPhysWorldEx()->RayTest(from, to);

		}


		if (mpAnimCtrComp)
		{
			//アニメーションコントローラ用のパラメータ設定
			mpAnimCtrComp->SetParam("Speed", forwardSpeed);
			mpAnimCtrComp->SetParam("IsGround", mpCharaCtrlComp->OnGround());
		}

		//if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Fire") == EHeld)
		//{
		//	auto vec = GetOwner()->GetForward();
		//	auto pos = GetOwner()->GetPosition();
		//	pos.z += 100.f;
		//	{
		//		auto a = GetOwner()->GetGame()->SpawnActor<SphereActor>();
		//		auto stk = a->CreateComponent<SelfKillTimerComponent>();
		//		a->SetPosition(pos + vec * 100.f);
		//		a->SetScale(50.f);
		//		auto scm = a->CreateComponent<SphereColliderComponent>();
		//		scm->InitCollisionObject(Vector3::Zero, 25.f);
		//		scm->SetFriction(0.9f);
		//		auto rb = a->CreateComponent<RigidBodyComponent>();

		//		auto vel = mpCharaCtrlComp->GetLinearVelocity();
		//		rb->SetLinearVelocity(vel);
		//		rb->ApplyForce(vec * 1000000.f);
		//	}
		//}
	}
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
