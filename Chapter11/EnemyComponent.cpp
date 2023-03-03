#include "GameEngineJec.h"
#include "EnemyComponent.h"

//コンストラクタ
EnemyComponent::EnemyComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
	, mpCharaCtrlComp(nullptr)
	, mTargetPos(Vector3::Zero)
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
	mpCharaCtrlComp = GetOwner()->GetComponent<CharacterControllerComponent>();
}

//更新処理
void EnemyComponent::Update(float deltaTime)
{
	// 前進
	float forwardSpeed = 200.f;
	auto dir = GetOwner()->GetForward() * forwardSpeed * deltaTime;
	mpCharaCtrlComp->SetWalkDirection(dir);

	// 旋回
	auto target = (mTargetPos - GetOwner()->GetPosition());
	target.Normalize();
	auto dot = Vector3::Dot(target, GetOwner()->GetForward());
	auto cross = Vector3::Cross(target, GetOwner()->GetForward());
	float angularSpeed = Math::Acos(dot);

	if (cross.z < 0.f) {
		mpCharaCtrlComp->SetAngularVelocity(Vector3(0, 0, angularSpeed));
	}
	else
	{
		mpCharaCtrlComp->SetAngularVelocity(Vector3(0, 0, -angularSpeed));
	}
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
	if (other.mActor->GetName() == "FireBall") {
		mOwner->SetState(Actor::EDead);
		other.mActor->SetState(Actor::EDead);
		mOwner->GetGame()->SetTimeDilation(0.2f);
		mRxDead.get_subscriber().on_next(2);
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
