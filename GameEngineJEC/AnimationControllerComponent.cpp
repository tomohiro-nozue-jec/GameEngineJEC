#include "Actor.h"
#include "Skeleton.h"
#include "SkeletalMeshComponent.h"
#include "StateMachine.h"
#include "AnimationControllerComponent.h"


//コンストラクタ
AnimationControllerComponent::AnimationControllerComponent(Actor* owner, int updateOrder)
	:StateMachineControllerComponent(owner, updateOrder)
{
}

//デストラクタ
AnimationControllerComponent::~AnimationControllerComponent()
{
}

void AnimationControllerComponent::InitAnimationController(const Skeleton* skeleton, SkeletalMeshComponent* skeleMechSomp)
{
	mSkeleton = skeleton;
	mSkeleMechComp = skeleMechSomp;
}
