#include "GameEngineJec.h"
#include "EnemyAttackAIStateMachine.h"
#include "EnemyActor.h"


void EnemyAttackAIStateMachine::Update(float deltaTime)
{
	if (!mpPawn) return;

	//3秒後に待機状態に移動
	if (mTimer > 3.f)
	{
		if (mOwner->ChangeState("EnemyIdleAIStateMachine") == 0)
		{
			printf("AIState:EnemyIdleAIStateMachine\n");
			return;
		}
	}

	//弾発射
	if(mTimer <= 0.f)
	{
		mpPawn->Attack();
	}

	mTimer += deltaTime;
}

void EnemyAttackAIStateMachine::OnEnter()
{
	//キャラクターコントローラーコンポーネントを取得
	mpPawn = static_cast<EnemyActor*>((static_cast<AIControllerActor*>(mOwner->GetOwner()))->GetPawn());
	if (!mpPawn) return;

	if (mpPawn) {
		//移動速度、回転速度を0にする
		mpPawn->AddMovementInput(Vector3::Zero);
	}

	//タイマーを進める
	mTimer = 0.f;
}

void EnemyAttackAIStateMachine::OnExit()
{
}

