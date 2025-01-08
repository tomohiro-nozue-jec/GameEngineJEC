#include "GameEngineJec.h"
#include "EnemyChaseAIStateMachine.h"

void EnemyChaseAIStateMachine::Update(float deltaTime)
{
	if (!mpPawn) return;

	//状態遷移のチェック
	auto targetActor = mOwner->GetOwner()->GetGame()->FindActor(mTargetActorName);
	if (targetActor)
	{
		//ターゲット方向へのベクトル
		auto targetDir = (targetActor->GetPosition() - mpPawn->GetPosition());

		//ベクトルの長さ（現在地と目的地との距離）
		auto length = targetDir.Length();

		//現在の前方向とターゲット方向の内積（ターゲットが視野角にはいっているか調べる）
		targetDir.Normalize();
		auto dot = Vector3::Dot(mpPawn->GetForward(), targetDir);

		//攻撃範囲内に入る
		if (length < 200.f && dot > 0.9f)
		{
			if( mOwner->ChangeState("EnemyAttackAIStateMachine") == 0)
			{
				printf("AIState:EnemyAttackAIStateMachine\n");
				return;
			}
		}

		//追跡範囲外に出る
		if (length > 400.f || dot < 0.f)
		{
			if (mOwner->ChangeState("EnemyIdleAIStateMachine") == 0)
			{
				printf("AIState:EnemyIdleAIStateMachine\n");
				return;
			}
		}
	}

	// 前進
	{
		auto dir = mpPawn->GetForward() * 100.f * deltaTime;
		mpPawn->SetWalkDirection(dir);
	}

	//方向の計算
	if (targetActor)
	{
		//ターゲット方向へのベクトル
		auto targetDir = (targetActor->GetPosition() - mpPawn->GetPosition());

		//現在のベクトルからターゲット方向へのベクトルの角度を算出
		auto angle = Vector3::CalcAngle(mpPawn->GetForward(), targetDir, mpPawn->GetUp());

		//毎秒最大90度回転できるように制限
		float speed = Math::Clamp(angle / deltaTime, -90.f, 90.f);

		//回転スピード設定
		mpPawn->SetAngularVelocity(Vector3(0, 0, speed * deltaTime));
	}
}

void EnemyChaseAIStateMachine::OnEnter()
{
	//キャラクターコントローラーコンポーネントを取得
	mpPawn = (static_cast<AIControllerActor*>(mOwner->GetOwner()))->GetPawn();

	if (mpPawn) {
		//移動速度を0にする
		mpPawn->SetWalkDirection(Vector3::Zero);
		//回転速度を0にする
		mpPawn->SetAngularVelocity(Vector3::Zero);
	}

	//ターゲットアクター名を取得
	mTargetActorName = mOwner->GetParam<std::string>("TargetActorName");
}

void EnemyChaseAIStateMachine::OnExit()
{
}

