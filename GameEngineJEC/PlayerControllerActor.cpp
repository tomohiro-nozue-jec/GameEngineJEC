#include "PlayerControllerActor.h"
#include "Game.h"
#include "InputSystem.h"
#include "PawnActor.h"
#include "InputComponent.h"

#include "SphereActor.h"
#include "SphereColliderComponent.h"
#include "RigidBodyComponent.h"


//コンストラクタ
PlayerControllerActor::PlayerControllerActor(Game* game, Actor* parent)
	:ControllerActor(game, parent)
	, mpInputCom(nullptr)
{
	mpInputCom = CreateComponent<InputComponent>();
}

//デストラクタ
PlayerControllerActor::~PlayerControllerActor()
{
}

void PlayerControllerActor::StartActor()
{
	ControllerActor::StartActor();

	SetUpInputComponent();
}

//更新後処理
void PlayerControllerActor::UpdateActor(float deltaTime)
{
	ControllerActor::UpdateActor(deltaTime);
}

void PlayerControllerActor::Possess(PawnActor* pPawn)
{
	if(pPawn->GetInputComponent() && GetPawn())
		GetPawn()->ClearPlayerInputComponent(pPawn->GetInputComponent());

	ControllerActor::Possess(pPawn);

	pPawn->SetUpPlayerInputComponent(pPawn->GetInputComponent());
}

void PlayerControllerActor::UnPossess()
{
}
