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
	////Ｚ軸90度回転
	//Quaternion rot(Vector3::UnitZ, Math::ToRadians(45.f));
	//mOwner->SetRotation(rot);

	////Y軸に毎秒100.f 移動
	//auto pos = mOwner->GetPosition();   //現在の位置を取得
	//pos.y += 100.f * deltaTime;       //毎フレームY軸＋方向に毎業100cm移動
	//mOwner->SetPosition(Vector3(0.f, 100.f, 0.f));

	//回転の処理
	if (!Math::NearZero(mAngularSpeed))
	{
		//現在の回転を取得
		Quaternion rot = mOwner->GetRotation();

		//現在の回転に回転を足す
		float angle = mAngularSpeed * deltaTime;
		Quaternion inc(Vector3::UnitZ, angle);
		rot = Quaternion::Concatenate(rot, inc);

		//回転をセット
		mOwner->SetRotation(rot);
	}

	//移動の処理
	if (!Math::NearZero(mForwardSpeed) || !Math::NearZero(mStrafeSpeed))
	{
		//現在の位置を取得
		Vector3 pos = mOwner->GetPosition();

		//現在の位置から前方に移動
		pos += mOwner->GetForward() * mForwardSpeed * deltaTime;
		//現在の位置から右に移動
		pos += mOwner->GetRight() * mStrafeSpeed * deltaTime;

		//移動をセット
		mOwner->SetPosition(pos);
	}

	//時間がきたら消滅
	{
		mLifeTimer -= deltaTime;
		if (mLifeTimer < 0.f)
			mOwner->SetState(Actor::EDead);
	}
}
