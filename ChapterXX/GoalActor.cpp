#include "GameEngineJEC.h"
#include "GoalActor.h"
#include "GoalComponent.h"


GoalActor::GoalActor(Game* game, Actor* parent)
	:Actor(game, parent)
{
	SetName("GOAL");

	mMeshComp = CreateComponent<MeshComponent>();
	mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_cube.gpmesh"));

	SetPosition(Vector3(1400.f, 0.f, 300.f));
	SetScale(Vector3(300.0f, 300.0f, 40.0f));

	mBoxCollComp = CreateComponent<BoxColliderComponent>();
	mBoxCollComp->SetIsTrigger(false);
	mBoxCollComp->InitCollisionObject(Vector3::Zero, GetScale() * 0.5f);
}

void GoalActor::UpdateActor(float deltaTime)
{
	Actor::UpdateActor(deltaTime);
}


void GoalActor::OnCollisionEnter(const Collision& other)
{
	Actor::OnCollisionEnter(other);

	printf("GoalActor::OnCollisionEnter()\n");
}