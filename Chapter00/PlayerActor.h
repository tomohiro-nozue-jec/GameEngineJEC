#pragma once
#include "GameEngineJEC.h"

class PlayerActor : public FollowActor
{
public:
	PlayerActor(class Game* game, class Actor* parent = nullptr);


	void SetVisible(bool visible);

	void OnCollisionEnter(const class Collision& other) override;
	void OnCollisionStay() override;
	void OnCollisionExit(const class Collision& other) override;
private:
	class AnimationControllerComponent* mAnimCtrlComp;
};
