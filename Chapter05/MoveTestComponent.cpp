#include "GameEngineJec.h"
#include "MoveTestComponent.h"

//コンストラクタ
MoveTestComponent::MoveTestComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
	, mAngularSpeed(0.0f)
	, mForwardSpeed(0.0f)
	, mStrafeSpeed(0.f)
{
}

//デストラクタ
MoveTestComponent::~MoveTestComponent()
{
}

//初回処理
void MoveTestComponent::Start()
{
}

//更新処理
void MoveTestComponent::Update(float deltaTime)
{
	if (!Math::NearZero(mAngularSpeed))
	{
		Quaternion rot = mOwner->GetRotation();
		float angle = mAngularSpeed * deltaTime;

		Quaternion inc(Vector3::UnitZ, angle);
		rot = Quaternion::Concatenate(rot, inc);

		mOwner->SetRotation(rot);
	}

	if (!Math::NearZero(mForwardSpeed) || !Math::NearZero(mStrafeSpeed))
	{
		Vector3 pos = mOwner->GetPosition();

		pos += mOwner->GetForward() * mForwardSpeed * deltaTime;
		pos += mOwner->GetRight() * mStrafeSpeed * deltaTime;

		mOwner->SetPosition(pos);
	}
}

//更新後処理
void MoveTestComponent::UpdateAfter(float deltaTime)
{
}

//インプット情報
void MoveTestComponent::ProcessInput(const InputState& state)
{
}

//ワールド行列更新時に呼ばれる
void MoveTestComponent::OnUpdateWorldTransform()
{
}

//他の コライダ と接触したときに呼び出される
void MoveTestComponent::OnCollisionEnter(const Collision& other)
{
}

//他の コライダ と接触中のときに呼び出される
void MoveTestComponent::OnCollisionStay()
{
}

//他の コライダ と離れたときに呼び出される
void MoveTestComponent::OnCollisionExit(const Collision& other)
{
}

//他の トリガーコリジョン と接触したときに呼び出される
void MoveTestComponent::OnTriggerEnter(const Collision& other)
{
}

//他の トリガーコリジョン と接触中のときに呼び出される
void MoveTestComponent::OnTriggerStay()
{
}

//他の トリガーコリジョン と離れたときに呼び出される
void MoveTestComponent::OnTriggerExit(const Collision& other)
{
}
