#include "GameEngineJec.h"
#include "EnemyComponent.h"

//コンストラクタ
EnemyComponent::EnemyComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
{
	mRxObservableDead = mRxDead.get_observable();
}

//デストラクタ
EnemyComponent::~EnemyComponent()
{
}

//初回処理
void EnemyComponent::Start()
{
}

//更新処理
void EnemyComponent::Update(float deltaTime)
{
}

//更新後処理
void EnemyComponent::UpdateAfter(float deltaTime)
{
}

//インプット情報
void EnemyComponent::ProcessInput(const InputState& state)
{
}

//ワールド行列更新時に呼ばれる
void EnemyComponent::OnUpdateWorldTransform()
{
}

//他の コライダ と接触したときに呼び出される
void EnemyComponent::OnCollisionEnter(const Collision& other)
{
	if (other.mActor->GetName() == "Player1") {
		mRxDead.get_subscriber().on_next(10);
		mOwner->SetState(Actor::EDead);
	}

	if (other.mActor->GetName() == "Player2") {
		mRxDead.get_subscriber().on_next(10);
		mOwner->SetState(Actor::EDead);
	}

	if (other.mActor->GetName() == "FireBall") {
		mRxDead.get_subscriber().on_next(10);
		mOwner->SetState(Actor::EDead);
		other.mActor->SetState(Actor::EDead);
	}
}

//他の コライダ と接触中のときに呼び出される
void EnemyComponent::OnCollisionStay()
{
}

//他の コライダ と離れたときに呼び出される
void EnemyComponent::OnCollisionExit(const Collision& other)
{
}

//他の トリガーコリジョン と接触したときに呼び出される
void EnemyComponent::OnTriggerEnter(const Collision& other)
{
}

//他の トリガーコリジョン と接触中のときに呼び出される
void EnemyComponent::OnTriggerStay()
{
}

//他の トリガーコリジョン と離れたときに呼び出される
void EnemyComponent::OnTriggerExit(const Collision& other)
{
}
