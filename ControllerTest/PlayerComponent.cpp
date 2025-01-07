#include "GameEngineJec.h"
#include "PlayerComponent.h"

//コンストラクタ
PlayerComponent::PlayerComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
{
	mRxObservableDead = mRxDead.get_observable();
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
	if (other.mActor->GetName() == "Enemy") {
		mRxDead.get_subscriber().on_next(0);
		mOwner->SetState(Actor::EDead);
	}
	if (other.mActor->GetName() == "EnemyFireBall")
	{
		mRxDead.get_subscriber().on_next(0);
		mOwner->SetState(Actor::EDead);
		other.mActor->SetState(Actor::EDead);
	}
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
