#pragma once
#include "GameEngineJEC.h"

class BlockScriptComponent : public Component
{
public:
	// Lower update order to update first
	BlockScriptComponent(class Actor* owner, int updateOrder = 100);
	//void Update(float deltaTime) override;
	void OnCollisionEnter(const class Collision& other) override;
	void OnTriggerEnter(const class Collision& other) override;

	int mLife;

	Rx::composite_subscription mRxSubscriptDead;
	Rx::observable<int> mRxObservableDead;

protected:
	Rx::subjects::subject <int> mRxDead;
};
