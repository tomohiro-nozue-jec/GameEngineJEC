#include "GameEngineJec.h"
#include "MoveComponent.h"

//コンストラクタ
ChapterMoveComponent::ChapterMoveComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
{
}

//デストラクタ
ChapterMoveComponent::~ChapterMoveComponent()
{
}

//初回処理
void ChapterMoveComponent::Start()
{
}

//更新処理
void ChapterMoveComponent::Update(float deltaTime)
{
}

//更新後処理
void ChapterMoveComponent::UpdateAfter(float deltaTime)
{
}

//インプット情報
void ChapterMoveComponent::ProcessInput()
{
}

//ワールド行列更新時に呼ばれる
void ChapterMoveComponent::OnUpdateWorldTransform()
{
}

//他の コライダ と接触したときに呼び出される
void ChapterMoveComponent::OnCollisionEnter(const Collision &other)
{
}

//他の コライダ と接触中のときに呼び出される
void ChapterMoveComponent::OnCollisionStay()
{
}

//他の コライダ と離れたときに呼び出される
void ChapterMoveComponent::OnCollisionExit(const Collision &other)
{
}

//他の トリガーコリジョン と接触したときに呼び出される
void ChapterMoveComponent::OnTriggerEnter(const Collision &other)
{
}

//他の トリガーコリジョン と接触中のときに呼び出される
void ChapterMoveComponent::OnTriggerStay()
{
}

//他の トリガーコリジョン と離れたときに呼び出される
void ChapterMoveComponent::OnTriggerExit(const Collision &other)
{
}

//他の コライダ と接触したときに呼び出される
void ChapterMoveComponent::OnCollisionEnter2D(const Collision2D &other)
{
}

//他の コライダ と接触中のときに呼び出される
void ChapterMoveComponent::OnCollisionStay2D()
{
}

//他の コライダ と離れたときに呼び出される
void ChapterMoveComponent::OnCollisionExit2D(const Collision2D &other)
{
}

//他の トリガーコリジョン と接触したときに呼び出される
void ChapterMoveComponent::OnTriggerEnter2D(const Collision2D &other)
{
}

//他の トリガーコリジョン と接触中のときに呼び出される
void ChapterMoveComponent::OnTriggerStay2D()
{
}

//他の トリガーコリジョン と離れたときに呼び出される
void ChapterMoveComponent::OnTriggerExit2D(const Collision2D &other)
{
}
