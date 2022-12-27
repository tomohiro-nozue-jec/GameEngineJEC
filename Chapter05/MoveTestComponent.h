#pragma once
#include "Component.h"

class MoveTestComponent : public Component
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] owner アクターインスタンスのポインタ
	* @param[in] updateOrder 更新処理の優先順位
	*/
	// (the lower the update order, the earlier the component updates)
	MoveTestComponent(class Actor* owner, int updateOrder = 10);

	/**
	* デストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	virtual ~MoveTestComponent();

	/**
	* 初回処理
	*
	*/
	void Start() override;

	/**
	* 更新処理
	*
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*/
	void Update(float deltaTime) override;

	void SetAngularSpeed(float speed) { mAngularSpeed = speed; }
	void SetForwardSpeed(float speed) { mForwardSpeed = speed; }
	void SetStrafeSpeed(float speed) { mStrafeSpeed = speed; }
	void SetLifeTimer(float timer) { mLifeTimer = timer; }

protected:
	float mAngularSpeed;
	float mForwardSpeed;
	float mStrafeSpeed;
	float mLifeTimer;
};
