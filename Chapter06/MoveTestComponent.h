#pragma once
#include "Component.h"

class MoveTestComponent : public Component
{
public:
	//コンストラクタ
	MoveTestComponent(class Actor* owner, int updateOrder = 10);

	//デストラクタ
	virtual ~MoveTestComponent();

	//初回処理
	void Start() override;

	//更新処理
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
