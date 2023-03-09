#include "GameEngineJec.h"
#include "PlayerComponent.h"


//コンストラクタ
PlayerComponent::PlayerComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
	, mpCharaCtrlComp(nullptr)
	, mpRigitBodyComp(nullptr)
	, mRecastTimer(3.f)
{
	mRxObservableDead = mRxDead.get_observable();
}

//デストラクタ
PlayerComponent::~PlayerComponent()
{
	mRxSubscriptDead.clear();
}

//初回処理
void PlayerComponent::Start()
{
	mpCharaCtrlComp = mOwner->GetComponent<CharacterControllerComponent>();
	mpRigitBodyComp = mOwner->GetComponent<RigidBodyComponent>();

	auto period = std::chrono::seconds(3);
	mRxSubscriptDead = mRxObservableDead
		.subscribe([this](float) { 
		mOwner->GetGame()->SetTimeDilation(0.3f);
	});

	mRxSubscriptDead = mRxObservableDead
		.delay(period, rxcpp::observe_on_new_thread())
		.subscribe([this](float speed) {
		mOwner->GetGame()->SetTimeDilation(speed);
		mOwner->SetState(Actor::EDead);
	});
}

//更新処理
void PlayerComponent::Update(float deltaTime)
{
	//キャラクターコントロールの場合
	if (mpCharaCtrlComp)
	{
#if 1
		// 前進
		float forwardSpeed = 200.0f * GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveFoward");
		auto dir = GetOwner()->GetForward() * forwardSpeed * deltaTime;
		mpCharaCtrlComp->SetWalkDirection(dir);

		// 旋回
		float angularSpeed = Math::Pi * GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight");
		if (!mpCharaCtrlComp->OnGround()) { angularSpeed *= 0.25f; }
		mpCharaCtrlComp->SetAngularVelocity(Vector3(0, 0, angularSpeed));
#else
		// 前進
		float forwardSpeed = 200.0f * GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveFoward");
		auto dir = GetOwner()->GetForward() * forwardSpeed * deltaTime;
		// 横移動
		float strafeSpeed = 200.0f * GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight");
		dir += GetOwner()->GetRight() * strafeSpeed * deltaTime;

		mpCharaCtrlComp->SetWalkDirection(dir);
#endif

		// ジャンプ
		if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Jump") == EPressed
			&& mpCharaCtrlComp->OnGround())
		{
			mpCharaCtrlComp->ApplyImpulse(Vector3(0.f, 0.f, 600.f));
		}
	}
	//リジッドボディの場合（Unity同様におすすめではないけど、、、一応やってみた）
	else if (mpRigitBodyComp)
	{
		auto foward = GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveFoward");
		auto right = GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight");
		auto pos = GetOwner()->GetPosition();
		pos += Vector3(foward, right, 0.f) * 300.f * deltaTime;

		btTransform mat;
		mat.setIdentity();
		mat.setOrigin(btVector3(pos.x, pos.y, pos.z));
		mpRigitBodyComp->GetRigitBody()->setWorldTransform(mat);
	}

	//弾発射
	if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Fire") == EPressed && mRecastTimer >= 0.2f)
	{
		auto vec = GetOwner()->GetForward();
		auto pos = GetOwner()->GetPosition();
		{
			auto a = GetOwner()->GetGame()->SpawnActor<SphereActor>();
			a->SetName("FireBall");
			auto stk = a->CreateComponent<SelfKillTimerComponent>();
			a->SetPosition(pos + vec * 100.f);
			a->SetScale(50.f);
			auto scm = a->CreateComponent<SphereColliderComponent>();
			scm->InitCollisionObject(Vector3::Zero, 25.f);
			scm->SetFriction(0.9f);
			auto rb = a->CreateComponent<RigidBodyComponent>();
			rb->ApplyForce(vec * 1000.f * 10 * 60.f); // 方向　ｘ　加速度　ｘ　重さ　ｘ　60フレーム（60:１フレームだけしか力を加えないから）
			//rb->ApplyCentralImpulse(vec * 1000.f * 10.f * 60.f); //方向　ｘ　速度　ｘ　重さ　ｘ　60フレーム
			//rb->SetLinearVelocity(vec * 1000.f);
			rb->SetGravity(Vector3::Zero);
			mRecastTimer = 0.f;		}
	}
	mRecastTimer += deltaTime;
}

//更新後処理
void PlayerComponent::UpdateAfter(float deltaTime)
{
}

//インプット情報
void PlayerComponent::ProcessInput(const InputState& state)
{
}

//ワールド行列更新時に呼ばれる
void PlayerComponent::OnUpdateWorldTransform()
{
}

//他の コライダ と接触したときに呼び出される
void PlayerComponent::OnCollisionEnter(const Collision& other)
{
	if (other.mActor->GetName() == "Enemy" || other.mActor->GetName() == "EnemyFireBall")
	{
		other.mActor->SetState(Actor::EDead);
		mRxDead.get_subscriber().on_next(1.f);
	}

}

//他の コライダ と接触中のときに呼び出される
void PlayerComponent::OnCollisionStay()
{
}

//他の コライダ と離れたときに呼び出される
void PlayerComponent::OnCollisionExit(const Collision& other)
{
}

//他の トリガーコリジョン と接触したときに呼び出される
void PlayerComponent::OnTriggerEnter(const Collision& other)
{
}

//他の トリガーコリジョン と接触中のときに呼び出される
void PlayerComponent::OnTriggerStay()
{
}

//他の トリガーコリジョン と離れたときに呼び出される
void PlayerComponent::OnTriggerExit(const Collision& other)
{
}
