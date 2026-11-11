#include "GameEngineJec.h"
#include "PlayerComponent.h"

//コンストラクタ
PlayerComponent::PlayerComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
	, mpCharMoveComp(nullptr)
	, mpAnimCtrComp(nullptr)
	, mpAbilitySysComp(nullptr)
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
	mpAbilitySysComp = GetOwner()->GetComponent<AbilitySystemComponent>();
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
		float angularSpeed = Math::ToRadians( 90.f*GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight"));
		if (!mpCharMoveComp->OnGround()) { angularSpeed *= 0.25f; }
		mpCharMoveComp->SetAngularVelocity(Vector3(0, 0, angularSpeed));

		// ジャンプ（入力ID/タグはUE5準拠でタグ発動のみに統一)
		if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Jump") == EPressed)
		{
			if (mpAbilitySysComp)
			{
				mpAbilitySysComp->TryActivateAbilityByTag("Ability.Movement.Jump");
				mpAbilitySysComp->TryActivateAbilityByTag("Ability.Movement.Hello2");
			}
		}

		if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Fire") == EPressed)
		{
			auto from = mOwner->GetPosition();
			auto to = from + mOwner->GetForward() * 500.f;
#if 0
			PhysWorldEx::RayHitResults hitResults;
			mOwner->GetGame()->GetPhysWorldEx()->RayTest(from, to, hitResults);
#else
			Actor* actor = nullptr;
			mOwner->GetGame()->GetPhysWorldEx()->RayTestOne(from, to, &actor);
#endif

			if (mpAbilitySysComp)
			{
				mpAbilitySysComp->TryActivateAbilityByTag("Ability.Movement.Hello");
				mpAbilitySysComp->TryActivateAbilityByTag("Ability.Movement.Fire");


				{
					GameplayEventData payload;
					payload.EventMagnitude = 10.f;
					mpAbilitySysComp->SendGameplayEventToActor(mOwner, "Event.Hit", payload);					
				}
			}
		}

		if (mpAnimCtrComp)
		{
			//アニメーションコントローラ用のパラメータ設定
			mpAnimCtrComp->SetParam("Speed", forwardSpeed);
			mpAnimCtrComp->SetParam("IsGround", mpCharMoveComp->OnGround());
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
