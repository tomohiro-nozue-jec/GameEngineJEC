#pragma once
#include "GameEngineJEC.h"

class BarActor : public Actor
{
public:
	BarActor(class Game* game, Actor* parent = nullptr);
	void ActorInput(const struct InputState& state) override;
	void OnCollisionEnter(const class Collision& other) override;
	void OnCollisionStay() override;
	void OnCollisionExit(const class Collision& other) override;
	void UpdateActor(float deltaTime) override;

private:
	class MoveComponent* mMoveComp;
	class BoxColliderComponent* mBoxCollComp;
};
