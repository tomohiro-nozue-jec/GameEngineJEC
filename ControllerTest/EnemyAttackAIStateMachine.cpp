#include "GameEngineJec.h"
#include "EnemyAttackAIStateMachine.h"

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
		auto vec = mpPawn->GetForward();
		auto pos = mpPawn->GetPosition();

		auto a = mOwner->GetOwner()->GetGame()->SpawnActor<SphereActor>();
		a->SetName("EnemyFireBall");
		auto stk = a->CreateComponent<SelfKillTimerComponent>();
		a->SetPosition(pos + vec * 40.f);
		a->InitObject(10.f);
		auto scm = a->CreateComponent<SphereColliderComponent>();
		scm->SetIsTrigger(false);
		scm->InitCollisionObject(Vector3::Zero, 10.f);
		scm->SetFriction(0.9f);
		auto rb = a->CreateComponent<RigidBodyComponent>();
		rb->ApplyForce(vec * 300.f * 10 * 60.f); // 方向　ｘ　加速度　ｘ　重さ　ｘ　60フレーム（60:１フレームだけしか力を加えないから）
		rb->SetGravity(Vector3::Zero);
	}

	mTimer += deltaTime;
}

void EnemyAttackAIStateMachine::OnEnter()
{
	//キャラクターコントローラーコンポーネントを取得
	mpPawn = (static_cast<AIControllerActor*>(mOwner->GetOwner()))->GetPawn();
	if (!mpPawn) return;

	if (mpPawn) {
		//移動速度を0にする
		mpPawn->SetWalkDirection(Vector3::Zero);
		//回転速度を0にする
		mpPawn->SetAngularVelocity(Vector3::Zero);
	}

	//タイマーを進める
	mTimer = 0.f;
}

void EnemyAttackAIStateMachine::OnExit()
{
}

