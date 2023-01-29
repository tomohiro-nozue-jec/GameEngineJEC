#include "GameEngineJec.h"
#include "BarComponent.h"

//コンストラクタ
BarComponent::BarComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
	, mpCharaCtrlComp(nullptr)
{
}

//デストラクタ
BarComponent::~BarComponent()
{
}

//初回処理
void BarComponent::Start()
{
	mpCharaCtrlComp = GetOwner()->GetComponent<CharacterControllerComponent>();
}

//更新処理
void BarComponent::Update(float deltaTime)
{
	if (mpCharaCtrlComp)
	{
		// 左右
		float strafeSpeed = 400.0f * GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight");
		auto dir = GetOwner()->GetRight() * strafeSpeed * deltaTime;
		mpCharaCtrlComp->SetWalkDirection(dir);

		if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Fire") == EPressed)
		{
			//ボール
			auto a = GetOwner()->GetGame()->SpawnActor<SphereActor>();
			a->SetPosition(GetOwner()->GetPosition() + Vector3(0, 0, 20.f));
			a->SetScale(Vector3(10.f, 10.f, 10.f));
			a->SetName("ball");
			auto bcm = a->CreateComponent<SphereColliderComponent>();
			bcm->InitCollisionObject(Vector3::Zero, 5.f);
			bcm->SetFriction(0.2f);
			bcm->SetRestitution(1.f);
			auto rb = a->CreateComponent<RigidBodyComponent>();
			rb->SetLinearFactor(Vector3(0.f, 1.f, 1.f));
			rb->SetGravity(Vector3(0, 0.f, 0.f));
			rb->ApplyForce(Vector3(0.f, 100000.f, 60000.f));
		}
	}
}

//更新後処理
void BarComponent::UpdateAfter(float deltaTime)
{
}

//インプット情報
void BarComponent::ProcessInput(const InputState& state)
{
}

//ワールド行列更新時に呼ばれる
void BarComponent::OnUpdateWorldTransform()
{
}

//他の コライダ と接触したときに呼び出される
void BarComponent::OnCollisionEnter(const Collision& other)
{
}

//他の コライダ と接触中のときに呼び出される
void BarComponent::OnCollisionStay()
{
}

//他の コライダ と離れたときに呼び出される
void BarComponent::OnCollisionExit(const Collision& other)
{
}

//他の トリガーコリジョン と接触したときに呼び出される
void BarComponent::OnTriggerEnter(const Collision& other)
{
}

//他の トリガーコリジョン と接触中のときに呼び出される
void BarComponent::OnTriggerStay()
{
}

//他の トリガーコリジョン と離れたときに呼び出される
void BarComponent::OnTriggerExit(const Collision& other)
{
}
