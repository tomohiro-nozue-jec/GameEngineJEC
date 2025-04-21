#include "AIControllerActor.h"
#include "PawnActor.h"

//コンストラクタ
AIControllerActor::AIControllerActor(Game* game, Actor* parent)
	:ControllerActor(game, parent)
{
	mpAICtrlComp = CreateComponent<AIControllerComponent>();
}

//デストラクタ
AIControllerActor::~AIControllerActor()
{
}

void AIControllerActor::Possess(PawnActor* pPawn)
{
	ControllerActor::Possess(pPawn);
	pPawn->Possess();
}


void AIControllerActor::UnPossess()
{
	ControllerActor::UnPossess();
}