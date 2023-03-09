#include "GameEngineJec.h"
#include "EnemyAIStateMachine.h"
#include "EnemyComponent.h"

void EnemyAiPatrol::Update(float deltaTime)
{
	auto targetName = mOwner->GetParam<std::string>("TargetActorName");	
	auto target= mOwner->GetOwner()->GetGame()->FindActor(targetName);
	if (target)
	{
		auto dir = (mOwner->GetOwner()->GetPosition() - target->GetPosition());
		if (dir.Length() < 150.f)
		{
			mOwner->ChangeState("Attack");
			printf("AIState:Attack\n");
		}
	}
}

void EnemyAiPatrol::OnEnter()
{
}

void EnemyAiPatrol::OnExit()
{
}

void EnemyAiAttack::Update(float deltaTime)
{
	auto targetName = mOwner->GetParam<std::string>("TargetActorName");
	auto target = mOwner->GetOwner()->GetGame()->FindActor(targetName);
	if (target)
	{
		auto dir = (target->GetPosition() - mOwner->GetOwner()->GetPosition());
		if (dir.Length() >= 150.f)
		{
			mOwner->ChangeState("Patrol");
			printf("AIState:Patrol\n");
		}

		auto ec = mOwner->GetOwner()->GetComponent<EnemyComponent>();
		ec->mTargetPos = target->GetPosition();

		//弾発射
		if (mRecastTimer >= 1.f)
		{
			auto vec = mOwner->GetOwner()->GetForward();
			auto pos = mOwner->GetOwner()->GetPosition();
			{
				auto a = mOwner->GetOwner()->GetGame()->SpawnActor<SphereActor>();
				a->SetName("EnemyFireBall");
				auto stk = a->CreateComponent<SelfKillTimerComponent>();
				a->SetPosition(pos + vec * 40.f);
				a->SetScale(20.f);
				auto scm = a->CreateComponent<SphereColliderComponent>();
				scm->SetIsTrigger(false);
				scm->InitCollisionObject(Vector3::Zero, 10.f);
				scm->SetFriction(0.9f);
				auto rb = a->CreateComponent<RigidBodyComponent>();
				rb->ApplyForce(vec * 300.f * 10 * 60.f); // 方向　ｘ　加速度　ｘ　重さ　ｘ　60フレーム（60:１フレームだけしか力を加えないから）
				rb->SetGravity(Vector3::Zero);
				mRecastTimer = 0.f;
			}
		}
		mRecastTimer += deltaTime;
	}
	else
	{
		mOwner->ChangeState("Patrol");
		printf("AIState:Patrol\n");
	}
}

void EnemyAiAttack::OnEnter()
{
	mRecastTimer= 100.f;
}

void EnemyAiAttack::OnExit()
{
}