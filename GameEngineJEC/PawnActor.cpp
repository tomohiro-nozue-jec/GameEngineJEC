#include "PawnActor.h"
#include "ControllerActor.h"
#include "InputComponent.h"

//コンストラクタ
PawnActor::PawnActor(Game* game, Actor* parent)
	:Actor(game, parent)
	, mpControllerActor(nullptr)
	, mpCharMoveComp(nullptr)
	, mbInputComponentCreated(false)
{
	mpInputComponent = new InputComponent(this);
}

//デストラクタ
PawnActor::~PawnActor()
{
	if (GetController())
		GetController()->UnPossess();
}

void PawnActor::AddMovementInput(const Vector3& moveInput)
{
	if (mpCharMoveComp)
	{
		mpCharMoveComp->AddInputVector(moveInput);
	}
}

void PawnActor::Possess()
{
	if (!mbInputComponentCreated) {
		SetUpPlayerInputComponent(mpControllerActor->GetPawn()->GetInputComponent());
		mbInputComponentCreated = true;
	}
}
