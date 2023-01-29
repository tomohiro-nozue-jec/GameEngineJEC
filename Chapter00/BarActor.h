#pragma once
#include "GameEngineJEC.h"

class BarActor : public Actor
{
public:
	BarActor(class Game* game, Actor* parent = nullptr);

private:
	class CharacterControllerComponent* mCharaCtrlComp;

};
