#pragma once
#include "GameEngineJEC.h"

class GoalActor : public Actor
{
public:
	GoalActor(class Game* game, Actor* parent = nullptr);
	void UpdateActor(float deltaTime) override;
	void OnCollisionEnter(const class Collision& other) override;

private:
	class MeshComponent* mMeshComp;
	class BoxColliderComponent* mBoxCollComp;
};
