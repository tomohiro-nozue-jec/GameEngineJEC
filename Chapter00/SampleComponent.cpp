#include "GameEngineJec.h"
#include "SampleComponent.h"

//コンストラクタ
SampleComponent::SampleComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
{
}

//デストラクタ
SampleComponent::~SampleComponent()
{
}

//初回処理
void SampleComponent::Start()
{
}

//更新処理
void SampleComponent::Update(float deltaTime)
{
	auto c2dcm = mOwner->GetComponent<Collider2DComponent>();
	//c2dcm->GetBody()->ApplyForceToCenter(b2Vec2(100000.f, 0.f),true);
	//c2dcm->GetBody()->SetLinearVelocity(b2Vec2(100000.f, 0.f));
	if (c2dcm)
	{
		auto pos = c2dcm->GetBody()->GetPosition();
		auto vec = c2dcm->GetBody()->GetLinearVelocity();
		printf("pos.x=%f,pos.y=%f vec.x= %f, vec.y= %f\n", pos.x * 100.f, pos.y * 100.f, vec.x * 100.f, vec.y * 100.f);
	}
}

//更新後処理
void SampleComponent::UpdateAfter(float deltaTime)
{
}

//インプット情報
void SampleComponent::ProcessInput(const InputState& state)
{
}

//ワールド行列更新時に呼ばれる
void SampleComponent::OnUpdateWorldTransform()
{
}

//他の コライダ と接触したときに呼び出される
void SampleComponent::OnCollisionEnter(const Collision& other)
{
}

//他の コライダ と接触中のときに呼び出される
void SampleComponent::OnCollisionStay()
{
}

//他の コライダ と離れたときに呼び出される
void SampleComponent::OnCollisionExit(const Collision& other)
{
}

//他の トリガーコリジョン と接触したときに呼び出される
void SampleComponent::OnTriggerEnter(const Collision& other)
{
}

//他の トリガーコリジョン と接触中のときに呼び出される
void SampleComponent::OnTriggerStay()
{
}

//他の トリガーコリジョン と離れたときに呼び出される
void SampleComponent::OnTriggerExit(const Collision& other)
{
}