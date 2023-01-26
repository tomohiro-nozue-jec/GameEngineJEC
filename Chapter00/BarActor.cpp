#include "GameEngineJEC.h"
#include "BarActor.h"
#include "BulletCollision\CollisionDispatch\btGhostObject.h"


BarActor::BarActor(Game* game, Actor* parent)
	:Actor(game, parent)
{
	auto mc = CreateComponent<MeshComponent>();
	mc->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_cube.gpmesh"));

	mMoveComp = CreateComponent<MoveComponent>();
	mMoveComp->SetStrafeSpeed(5.f);

	SetPosition(Vector3(0.f, 0.f, 10.f));
	SetScale(Vector3(20.f, 100.f, 20.f));
	auto bcm = CreateComponent<BoxColliderComponent>();
	bcm->InitCollisionObject(Vector3::Zero, GetScale() * 0.5f);
	bcm->SetFriction(0.f);
	bcm->SetRestitution(1.f);

	{
		auto pGhostObject = bcm->GetGhostObject();
		pGhostObject->setCollisionFlags(pGhostObject->getCollisionFlags() | btCollisionObject::CF_CHARACTER_OBJECT);

		//フィルダーたけリセットの機能の確認ができなかったのでRemoveしてます。
		GetGame()->GetPhysWorldEx()->RemoveCollisionObject(pGhostObject);
		GetGame()->GetPhysWorldEx()->AddCollisionObject(pGhostObject, btBroadphaseProxy::CharacterFilter, btBroadphaseProxy::StaticFilter | btBroadphaseProxy::DefaultFilter);
	}
}

void BarActor::ActorInput(const struct InputState& state)
{
	float rightSpeed = 0.0f;
	rightSpeed += Math::Pi * GetGame()->GetInputSystem()->GetAxisMapingValue("MoveRight")* 100.f;
	mMoveComp->SetStrafeSpeed(rightSpeed);
}

void BarActor::OnCollisionEnter(const Collision& other)
{
	Actor::OnCollisionEnter(other);

	printf("BarActor::OnCollisionEnter()\n");
}

void BarActor::OnCollisionStay()
{
	Actor::OnCollisionStay();

	mMoveComp->SetStrafeSpeed(mMoveComp->GetStrafeSpeed() * -1.f);

	printf("BarActor::OnCollisionStay()\n");
}

void BarActor::OnCollisionExit(const Collision& other)
{
	Actor::OnCollisionExit(other);

	printf("BarActor::OnCollisionExit()\n");
}

void BarActor::UpdateActor(float deltaTime)
{
	Actor::UpdateActor(deltaTime);
}