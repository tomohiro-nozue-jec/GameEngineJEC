#include "PawnActor.h"
#include "ControllerActor.h"
#include "InputComponent.h"

//コンストラクタ
PawnActor::PawnActor(Game* game, Actor* parent)
	:Actor(game, parent)
	, mpController(nullptr)
	, mpInputCom(nullptr)
{
	mpCharMoveCom = CreateComponent<CharacterMoveComponent>();
	mpInputCom = CreateComponent<InputComponent>();
}

//デストラクタ
PawnActor::~PawnActor()
{
	if (mpController) {
		mpController->UnPossess();
		mpController = nullptr;
	}
}

InputComponent* PawnActor::GetInputComponent()
{
	return mpInputCom;
}
