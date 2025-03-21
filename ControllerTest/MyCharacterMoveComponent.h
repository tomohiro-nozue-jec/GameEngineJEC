#pragma once
#include "GameEngineJEC.h"

class MyCharacterMoveComponent : public CharacterMoveComponentEx
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	MyCharacterMoveComponent(class Actor* owner, int updateOrder = 100);

	/**
	* デストラクタ
	*
	*/
	~MyCharacterMoveComponent();

	void Update(float deltaTime) override;

	void MoveForward(float forwad, float deltaTime);
	void MoveRight(float right, float deltaTime);

	void SetForwardSpeed(const float forwardSpeed) { mForwardSpeed = forwardSpeed; }
	void SetAngularSpeed(const float angularSpeed) { mAngularSpeed = angularSpeed; }

private:
	float	mForwardSpeed;
	float	mAngularSpeed;

};
