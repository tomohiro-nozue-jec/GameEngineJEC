#include "Actor.h"
#include "StateMachine.h"
#include "AIControllerComponent.h"

//コンストラクタ
AIControllerComponent::AIControllerComponent(Actor* owner, int updateOrder)
	:StateMachineControllerComponent(owner, updateOrder)
{
}

//デストラクタ
AIControllerComponent::~AIControllerComponent()
{
}