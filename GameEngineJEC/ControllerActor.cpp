#include "ControllerActor.h"
#include "Game.h"
#include "PawnActor.h"


//コンストラクタ
ControllerActor::ControllerActor(Game* game, Actor* parent)
	:Actor(game, parent)
	, mpControlledPawn(nullptr)
{
}

//デストラクタ
ControllerActor::~ControllerActor()
{
	UnPossess();
}

void ControllerActor::Possess(PawnActor* pPawn) {
	mpControlledPawn = pPawn;
	pPawn->SetController(this);
}


void ControllerActor::UnPossess() {
	if (mpControlledPawn) {
		mpControlledPawn = nullptr;
	}
}

