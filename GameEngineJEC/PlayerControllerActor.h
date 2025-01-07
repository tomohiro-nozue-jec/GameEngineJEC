#pragma once

#include "ControllerActor.h"

class PlayerControllerActor : public ControllerActor
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	PlayerControllerActor(class Game* game, Actor* parent = nullptr);

	/**
	* デストラクタ
	*
	*/
	~PlayerControllerActor();

	void StartActor() override;

	/**
	* 更新処理
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*
	*/
	void UpdateActor(float deltaTime) override;

	void SetForwardSpeed(const float forwardSpeed) { mForwardSpeed = forwardSpeed; }
	const float GetForwardSpeed() const { return mForwardSpeed; }
	void SetAngularSpeed(const float angularSpeed) { mAngularSpeed = angularSpeed; }

private:
	float	mForwardSpeed;
	float	mAngularSpeed;

	class InputComponent* mpInputCom;
};
