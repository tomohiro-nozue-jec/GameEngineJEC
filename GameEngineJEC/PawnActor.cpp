#include "PawnActor.h"
#include "ControllerActor.h"
#include "InputComponent.h"

//コンストラクタ
PawnActor::PawnActor(Game* game, Actor* parent)
	:Actor(game, parent)
	, mpControllerActor(nullptr)
{
	mpCharMoveCom = CreateComponent<CharacterMoveComponent>();
}

//デストラクタ
PawnActor::~PawnActor()
{
}
