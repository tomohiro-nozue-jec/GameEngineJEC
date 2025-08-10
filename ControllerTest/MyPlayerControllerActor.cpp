#include "GameEngineJEC.h"
#include "MyPlayerControllerActor.h"
#include "PlayerActor.h"


//コンストラクタ
MyPlayerControllerActor::MyPlayerControllerActor(Game* game, Actor* parent)
	:PlayerControllerActor(game, parent)
{
}

//デストラクタ
MyPlayerControllerActor::~MyPlayerControllerActor()
{
}

void MyPlayerControllerActor::SetUpInputComponent()
{
}