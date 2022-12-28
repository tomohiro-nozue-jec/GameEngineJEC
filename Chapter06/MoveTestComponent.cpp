#include "GameEngineJec.h"
#include "MoveTestComponent.h"

//コンストラクタ
MoveTestComponent::MoveTestComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
	, mAngularSpeed(0.0f)
	, mForwardSpeed(0.0f)
	, mStrafeSpeed(0.f)
	, mLifeTimer(3.f)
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

	{
		mLifeTimer -= deltaTime;
		if (mLifeTimer < 0.f)
			mOwner->SetState(Actor::EDead);
	}
}
