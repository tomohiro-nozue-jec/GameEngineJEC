#include "Actor.h"
#include "Skeleton.h"
#include "SkeletalMeshComponent.h"
#include "StateMachine.h"
#include "AnimationControllerComponent.h"


//コンストラクタ
AnimationControllerComponent::AnimationControllerComponent(Actor* owner, int updateOrder,  Skeleton const * skeleton, SkeletalMeshComponent * skeleMechSomp)
	:StateMachineControllerComponent(owner, updateOrder),
	mSkeleton(skeleton),
	mSkeleMechComp(skeleMechSomp)
{
}

//デストラクタ
AnimationControllerComponent::~AnimationControllerComponent()
{
}