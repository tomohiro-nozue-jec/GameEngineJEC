#include "AIControllerActor.h"


//コンストラクタ
AIControllerActor::AIControllerActor(Game* game, Actor* parent)
	:ControllerActor(game, parent)
{
	mpAICtrlComp = CreateComponent<AIControllerComponent>();
}

//デストラクタ
AIControllerActor::~AIControllerActor()
{
	UnPossess();
}


void AIControllerActor::UnPossess()
{
	ControllerActor::UnPossess();
	this->SetState(Actor::EDead);
}
