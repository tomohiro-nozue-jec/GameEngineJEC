#include "GameEngineJec.h"
#include "PlayerComponent.h"

//コンストラクタ
PlayerComponent::PlayerComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
	, mpCharaCtrlComp(nullptr)
	, mpRigitBodyComp(nullptr)
{
}

//デストラクタ
PlayerComponent::~PlayerComponent()
{
}

//初回処理
void PlayerComponent::Start()
{
	mpCharaCtrlComp = GetOwner()->GetComponent<CharacterControllerComponent>();
	mpRigitBodyComp = GetOwner()->GetComponent<RigidBodyComponent>();
}

//更新処理
void PlayerComponent::Update(float deltaTime)
{
	//キャラクターコントロールの場合
	if (mpCharaCtrlComp)
	{
		auto cc = mpCharaCtrlComp->GetBtCharacterController();
		if (cc) { assert("cc is null."); }

#if 0
		// 前進
		// ※計算は 1/120　秒で ※これ、Bullet側でどうにかする予定。CharacterControllerのバグ？
		float forwardSpeed = 200.0f * GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveFoward");
		auto dir = GetOwner()->GetForward() * forwardSpeed * deltaTime * 0.5f;
		cc->setWalkDirection(btVector3(btScalar(dir.x), btScalar(dir.y), btScalar(dir.z)));

		// 旋回
		float angularSpeed = Math::Pi * GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight");
		if( cc->onGround() == false) { angularSpeed *= 0.25f; }
		cc->setAngularVelocity(btVector3(0, 0, btScalar(angularSpeed)));
#else
		// 前進
		// ※計算は 1/120　秒で ※これ、Bullet側でどうにかする予定。CharacterControllerのバグ？
		float forwardSpeed = 200.0f * GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveFoward");
		auto dir = GetOwner()->GetForward() * forwardSpeed * deltaTime*0.5f;
		// 横移動
		float lateralSpeed = 200.0f * GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight");
		dir += GetOwner()->GetRight() * lateralSpeed * deltaTime*0.5f;

		cc->setWalkDirection(btVector3(btScalar(dir.x), btScalar(dir.y), btScalar(dir.z)));
#endif

		// ジャンプ
		if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Jump")== EPressed
			&& cc->onGround())
		{
			cc->applyImpulse(btVector3(0.f, 0.f, 600.f));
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
	if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Fire") == EPressed)
	{
		auto vec = GetOwner()->GetForward();
		auto pos = GetOwner()->GetPosition();
		{
			auto a = new SphereActor(GetOwner()->GetGame());
			a->SetName("FireBall");
			auto stk = new SelfKillTimerComponent(a);
			a->SetPosition(pos + vec * 100.f);
			a->SetScale(50.f);
			auto scm = new SphereColliderComponent(a, false);
			scm->InitCollisionObject(Vector3::Zero, 25.f);
			scm->SetFriction(0.9f);
			auto rb = new RigidBodyComponent(a);
			rb->ApplyForce(vec * 1000000.f);
			rb->SetGravity(Vector3::Zero);
		}
	}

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
