#include "GameEngineJec.h"
#include "TestMouseComponent.h"
#include "RigidBody2DComponent.h"


//コンストラクタ
TestMouseComponent::TestMouseComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
{
}

//デストラクタ
TestMouseComponent::~TestMouseComponent()
{
}

//初回処理
void TestMouseComponent::Start()
{
	mPrePos = Vector2(mOwner->GetPosition().x, mOwner->GetPosition().y);
	pmRigidBody2D = mOwner->GetComponent< RigidBody2DComponent>();
}

//更新処理
void TestMouseComponent::Update(float deltaTime)
{
#if 0
	//mOwner->GetOwner()->GetGame()->GetInputSystem()->GetState().Mouse.GetButtonState(1)
	Vector2 pos = mOwner->GetGame()->GetInputSystem()->GetState().Mouse.GetPosition();
	mOwner->SetPosition(Vector3(pos.x - mOwner->GetGame()->GetRenderer()->GetScreenWidth() / 2.f,
		-pos.y + mOwner->GetGame()->GetRenderer()->GetScreenHeight() / 2.f, 0.f));

	//pos.x pos.y の値を表示
	static int count = 0;
	if (count % 300) {
		printf(" pos.x= %f, pos.y= %f ", pos.x, pos.y);
		printf(" pos.x= %f, pos.y= %f\n", pos.x - mOwner->GetGame()->GetRenderer()->GetScreenWidth() / 2.f,
			-pos.y + mOwner->GetGame()->GetRenderer()->GetScreenHeight() / 2.f);
	}

	count++;
#else
	Vector2 mousePos = mOwner->GetGame()->GetInputSystem()->GetState().Mouse.GetPosition();
	Vector2 localMousePos = Vector2(mousePos.x - mOwner->GetGame()->GetRenderer()->GetScreenWidth() / 2.f,
		-mousePos.y + mOwner->GetGame()->GetRenderer()->GetScreenHeight() / 2.f);
	Vector2 vel= localMousePos - mPrePos;
	pmRigidBody2D->SetLinearVelocity(vel*deltaTime*20);

	////pos.x pos.y の値を表示
	//static int count = 0;
	//if (count % 180 == 0) {
	//	printf("  mPrePos.x= %f,  mPrePos.y= %f ", mPrePos.x, mPrePos.y);
	//	printf(" localMousePos.x= %f, localMousePos.y= %f ", localMousePos.x, localMousePos.y);
	//	printf("      vel.x= %f,      vel.y= %f\n", vel.x, vel.y);
	//}
	//count++;
#endif
}

//更新後処理
void TestMouseComponent::UpdateAfter(float deltaTime)
{
	mPrePos = Vector2(mOwner->GetPosition().x, mOwner->GetPosition().y);
}

//インプット情報
void TestMouseComponent::ProcessInput(const InputState& state)
{
}

//ワールド行列更新時に呼ばれる
void TestMouseComponent::OnUpdateWorldTransform()
{
}

//他の コライダ と接触したときに呼び出される
void TestMouseComponent::OnCollisionEnter(const Collision &other)
{
}

//他の コライダ と接触中のときに呼び出される
void TestMouseComponent::OnCollisionStay()
{
}

//他の コライダ と離れたときに呼び出される
void TestMouseComponent::OnCollisionExit(const Collision &other)
{
}

//他の トリガーコリジョン と接触したときに呼び出される
void TestMouseComponent::OnTriggerEnter(const Collision &other)
{
}

//他の トリガーコリジョン と接触中のときに呼び出される
void TestMouseComponent::OnTriggerStay()
{
}

//他の トリガーコリジョン と離れたときに呼び出される
void TestMouseComponent::OnTriggerExit(const Collision &other)
{
}

//他の コライダ と接触したときに呼び出される
void TestMouseComponent::OnCollisionEnter2D(const Collision2D &other)
{
}

//他の コライダ と接触中のときに呼び出される
void TestMouseComponent::OnCollisionStay2D()
{
}

//他の コライダ と離れたときに呼び出される
void TestMouseComponent::OnCollisionExit2D(const Collision2D &other)
{
}

//他の トリガーコリジョン と接触したときに呼び出される
void TestMouseComponent::OnTriggerEnter2D(const Collision2D &other)
{
}

//他の トリガーコリジョン と接触中のときに呼び出される
void TestMouseComponent::OnTriggerStay2D()
{
}

//他の トリガーコリジョン と離れたときに呼び出される
void TestMouseComponent::OnTriggerExit2D(const Collision2D &other)
{
}
