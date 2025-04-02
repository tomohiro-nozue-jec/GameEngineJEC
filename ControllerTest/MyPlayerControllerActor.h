#pragma once
#include "GameEngineJEC.h"

class MyPlayerControllerActor : public PlayerControllerActor
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	MyPlayerControllerActor(class Game* game, Actor* parent = nullptr);

	/**
	* デストラクタ
	*
	*/
	~MyPlayerControllerActor();

	virtual void SetUpInputComponent() override;
	virtual void ClearInputComponent() override;

private:
};
