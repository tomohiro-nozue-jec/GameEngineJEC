#pragma once
#include "GameEngineJEC.h"

class BlockScriptComponent : public Component
{
public:
	// Lower update order to update first
	BlockScriptComponent(class Actor* owner, int updateOrder = 10);
	//void Update(float deltaTime) override;
	void OnCollisionEnter(const class Collision& other) override;
	void OnTriggerEnter(const class Collision& other) override;

	int mLife;

	boost::signals2::signal<void (int)> mDestroyDelegate;

};
