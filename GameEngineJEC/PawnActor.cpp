#include "PawnActor.h"
#include "ControllerActor.h"
#include "InputComponent.h"

//コンストラクタ
PawnActor::PawnActor(Game* game, Actor* parent)
	:Actor(game, parent)
	, mpControllerActor(nullptr)
	, mpCharMoveComp(nullptr)
{
	mpInputComponent = new InputComponent(this);
}

//デストラクタ
PawnActor::~PawnActor()
{
}

void PawnActor::AddMovementInput(const Vector3& moveInput)
{
	if (mpCharMoveComp)
	{
		mpCharMoveComp->AddInputVector(moveInput);
	}
}
