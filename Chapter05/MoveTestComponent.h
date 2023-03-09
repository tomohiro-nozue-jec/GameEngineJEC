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

	//各種速度の設定
	void SetAngularSpeed(float speed) { mAngularSpeed = speed; }
	void SetForwardSpeed(float speed) { mForwardSpeed = speed; }
	void SetStrafeSpeed(float speed) { mStrafeSpeed = speed; }

protected:
	float mAngularSpeed; //角速度
	float mForwardSpeed; //前後の速度
	float mStrafeSpeed;  //左右の速度;
};
