#include "GameEngineJec.h"
#include "EnemyPatrolAIStateMachine.h"

void EnemyPatrolAIStateMachine::Update(float deltaTime)
{
	if (!mpPawn) return;

	//プレイヤーが索敵範囲にったら追跡モード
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

		//索敵範囲内に入る
		if (length < 350.f && dot > 0.75f)
		{
			if (mOwner->ChangeState("EnemyChaseAIStateMachine") == 0)
			{
				printf("AIState:EnemyChaseAIStateMachine\n");
				return;
			}
		}
	}

	//目標位置付近に到着したら待機モード
	{
		//ターゲット方向へのベクトル
		auto targetDir = (mTargetPos - mpPawn->GetPosition());

		//ベクトルの長さ（現在地と目的地との距離）
		auto length = targetDir.Length();

		//距離が50より小さければ到達したことにする
		if (length < 50.f)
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
	{
		//ターゲット方向へのベクトル
		auto targetDir = (mTargetPos - mpPawn->GetPosition());

		//現在のベクトルからターゲット方向へのベクトルの角度を算出
		auto angle = Vector3::CalcAngle(mpPawn->GetForward(), targetDir, mpPawn->GetUp());

		//毎秒最大90度回転できるように制限
		float speed = Math::Clamp(angle / deltaTime, -90.f, 90.f);

		//回転スピード設定
		mpPawn->SetAngularVelocity(Vector3(0, 0, speed * deltaTime));
	}
}

void EnemyPatrolAIStateMachine::OnEnter()
{
	//キャラクターコントローラーコンポーネントを取得
	mpPawn = (static_cast<AIControllerActor*>(mOwner->GetOwner()))->GetPawn();

	if (mpPawn) {
		//移動速度を0にする
		mpPawn->SetWalkDirection(Vector3::Zero);
		//回転速度を0にする
		mpPawn->SetAngularVelocity(Vector3::Zero);
	}

	//巡回の目標位置を設定
	mTargetPos = Vector3(rand() % 601 - 300.f, rand() % 601 - 300.f, 25.0f);

	//ターゲットアクター名を取得
	mTargetActorName = mOwner->GetParam<std::string>("TargetActorName");
}

void EnemyPatrolAIStateMachine::OnExit()
{
}

