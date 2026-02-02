#include "GameEngineJEC.h"
#include "MyCharacterMoveComponent.h"
#include "PlayerActor.h"


//コンストラクタ
MyCharacterMoveComponent::MyCharacterMoveComponent(Actor* owner, int updateOrder)
	:CharacterMoveComponent(owner, updateOrder)
	, mForwardSpeed(0.f)
	, mAngularSpeed(0.f)
{
}

//デストラクタ
MyCharacterMoveComponent::~MyCharacterMoveComponent()
{
}

void MyCharacterMoveComponent::Update(float deltaTime)
{
	CharacterMoveComponent::Update(deltaTime);
	
	//前進
	MoveForward(GetInputVector().x, deltaTime);

	//回転
	MoveRight(GetInputVector().y, deltaTime);
}

void MyCharacterMoveComponent::MoveForward(float forwad, float deltaTime)
{
	float forwardSpeed = mForwardSpeed * forwad;
	auto dir = mOwner->GetForward() * forwardSpeed * deltaTime;
	SetWalkDirection(dir);
}

void MyCharacterMoveComponent::MoveRight(float right, float deltaTime)
{
	float angle = mAngularSpeed * right;
	if (!(OnGround())) { angle *= 0.25f; }
	SetAngularVelocity(Vector3(0, 0, Math::ToRadians(angle)));
}
