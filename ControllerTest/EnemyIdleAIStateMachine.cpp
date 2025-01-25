#include "GameEngineJec.h"
#include "EnemyIdleAIStateMachine.h"
#include "EnemyComponent.h"
#include "EnemyActor.h"


void EnemyIdleAIStateMachine::Update(float deltaTime)
{
	if (!mpPawn) return;

	//プレイヤーが索敵範囲にったら追跡モード
	auto targetActor = mOwner->GetOwner()->GetGame()->FindActor(mTargetActorName);
	if (targetActor)
	{
		//ターゲット方向へのベクトル
		auto targetDir = (targetActor->GetPosition() - mOwner->GetOwner()->GetPosition());

		//ベクトルの長さ（現在地と目的地との距離）
		auto length = targetDir.Length();

		//現在の前方向とターゲット方向の内積（ターゲットが視野角にはいっているか調べる）
		targetDir.Normalize();
		auto dot = Vector3::Dot(mOwner->GetOwner()->GetForward(), targetDir);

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

	//一定時間経過すると巡回
	if (mTimer > 3.f)
	{
		if (mOwner->ChangeState("EnemyPatrolAIStateMachine") == 0)
		{
			printf("AIState:EnemyPatrolAIStateMachine\n");
			return;
		}
	}

	//タイマーを進める
	mTimer += deltaTime;
}

void EnemyIdleAIStateMachine::OnEnter()
{
	//キャラクターコントローラーコンポーネントを取得
	mpPawn = static_cast<EnemyActor*>((static_cast<AIControllerActor*>(mOwner->GetOwner()))->GetPawn());

	if (mpPawn) {
		//移動速度を0にする
		mpPawn->MoveForward(0);
		//回転速度を0にする
		mpPawn->MoveRight(0);
	}

	//ターゲットアクター名を取得
	mTargetActorName = mOwner->GetParam<std::string>("TargetActorName");

	//タイマー
	mTimer = 0.f;
}

void EnemyIdleAIStateMachine::OnExit()
{
}
