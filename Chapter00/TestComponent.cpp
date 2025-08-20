#include "GameEngineJec.h"
#include "TestComponent.h"

//コンストラクタ
TestComponent::TestComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
{
}

//デストラクタ
TestComponent::~TestComponent()
{
}

//初回処理
void TestComponent::Start()
{
}

//更新処理
void TestComponent::Update(float deltaTime)
{
}

//更新後処理
void TestComponent::UpdateAfter(float deltaTime)
{
}

//インプット情報
void TestComponent::ProcessInput()
{
}

//ワールド行列更新時に呼ばれる
void TestComponent::OnUpdateWorldTransform()
{
}

//他の コライダ と接触したときに呼び出される
void TestComponent::OnCollisionEnter(const Collision &other)
{
	printf("OnCollisionEnter %s\n", other.mActor->GetName().c_str());
}

//他の コライダ と接触中のときに呼び出される
void TestComponent::OnCollisionStay()
{
	printf("OnCollisionStay\n");
}

//他の コライダ と離れたときに呼び出される
void TestComponent::OnCollisionExit(const Collision &other)
{
	printf("OnCollisionExit %s\n", other.mActor->GetName().c_str());
}

//他の トリガーコリジョン と接触したときに呼び出される
void TestComponent::OnTriggerEnter(const Collision &other)
{
	printf("OnTriggerEnter %s\n", other.mActor->GetName().c_str());
}

//他の トリガーコリジョン と接触中のときに呼び出される
void TestComponent::OnTriggerStay()
{
	printf("OnTriggerStay\n");
}

//他の トリガーコリジョン と離れたときに呼び出される
void TestComponent::OnTriggerExit(const Collision &other)
{
	printf("OnTriggerExit %s\n", other.mActor->GetName().c_str());
}

//他の コライダ と接触したときに呼び出される
void TestComponent::OnCollisionEnter2D(const Collision2D &other)
{
	printf("OnCollisionEnter2D %s\n", other.mActor->GetName().c_str());
}

//他の コライダ と接触中のときに呼び出される
void TestComponent::OnCollisionStay2D()
{
}

//他の コライダ と離れたときに呼び出される
void TestComponent::OnCollisionExit2D(const Collision2D &other)
{
	printf("OnCollisionExit2D %s\n", other.mActor->GetName().c_str());
}

//他の トリガーコリジョン と接触したときに呼び出される
void TestComponent::OnTriggerEnter2D(const Collision2D &other)
{
	printf("OnTriggerEnter2D %s\n", other.mActor->GetName().c_str());
}

//他の トリガーコリジョン と接触中のときに呼び出される
void TestComponent::OnTriggerStay2D()
{
}

//他の トリガーコリジョン と離れたときに呼び出される
void TestComponent::OnTriggerExit2D(const Collision2D &other)
{
	printf("OnTriggerExit2D %s\n", other.mActor->GetName().c_str());
}
