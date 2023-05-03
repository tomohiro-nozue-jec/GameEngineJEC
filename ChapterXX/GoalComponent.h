#pragma once
#include "Component.h"

class GoalComponent : public Component
{
public:
	// Lower update order to update first
	GoalComponent(class Actor* owner, int updateOrder = 100);

	void Update(float deltaTime) override;
	void OnTriggerEnter(const class Collision& other) override;
protected:
};
