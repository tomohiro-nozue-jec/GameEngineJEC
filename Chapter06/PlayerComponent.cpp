#include "GameEngineJec.h"
#include "PlayerComponent.h"

//コンストラクタ
PlayerComponent::PlayerComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
{
}

//デストラクタ
PlayerComponent::~PlayerComponent()
{
}

//初回処理
void PlayerComponent::Start()
{
	mRigitBodyComponent = GetOwner()->GetComponent<RigidBodyComponent>();
	//mRigitBodyComponent->ApplyForce(Vector3::Foward * 100000.f);
}

//更新処理
void PlayerComponent::Update(float deltaTime)

{
	float jump = 0.f;
	if (GetOwner()->GetGame()->GetInputSystem()->GetActionMapingState("Jump") ==EPressed)
	{
		jump = 9.8 * 100 * 10 + 10000 * 60; //F=ma ※ m:[g], a:[cm/ss]
	}
	auto foward= GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveFoward") * 5000.f;
	auto right= GetOwner()->GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight") * 5000.f;

	mRigitBodyComponent->ApplyForce(Vector3(foward, right, jump));  // 

}

//更新後処理
void PlayerComponent::UpdateAfter(float deltaTime)
{
}

//インプット情報
void PlayerComponent::ProcessInput(const InputState& state)
{
	//if( state.Keyboard.GetKeyState(SDL_SCANCODE_A)== EPressed)
	//	mRigitBodyComponent->ApplyForce(Vector3::Up * (9.8*100*10 + 10000*60));  // F=ma ※ m:[g], a:[cm/ss]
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
