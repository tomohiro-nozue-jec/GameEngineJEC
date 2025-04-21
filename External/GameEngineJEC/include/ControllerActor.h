#pragma once
#include "Actor.h"

class ControllerActor : public Actor
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	ControllerActor(class Game* game, Actor* parent = nullptr);

	/**
	* デストラクタ
	*
	*/
	~ControllerActor();

	class PawnActor* GetPawn() { return mpControlledPawn; }

	virtual void Possess(class PawnActor* pPawn);
	virtual void UnPossess();

private:

protected:
	class PawnActor * mpControlledPawn;
};
