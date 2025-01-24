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

	void SetForwardSpeed(const float forwardSpeed) { mForwardSpeed = forwardSpeed; }
	const float GetForwardSpeed() const { return mForwardSpeed; }
	void SetAngularSpeed(const float angularSpeed) { mAngularSpeed = angularSpeed; }

private:
	float	mForwardSpeed;
	float	mAngularSpeed;
};
