#include "AnimationStateMachine.h"
#include "Shader.h"
#include "Mesh.h"
#include "Actor.h"
#include "Game.h"
#include "Renderer.h"
#include "Texture.h"
#include "VertexArray.h"
#include "Animation.h"
#include "Skeleton.h"
#include "SkeletalMeshComponent.h"
#include "AnimationControllerComponent.h"

//コンストラクタ
AnimationControllerComponent::AnimationControllerComponent(Actor* owner, int updateOrder,  Skeleton const * skeleton, SkeletalMeshComponent * skeleMechSomp)
	:Component(owner, updateOrder),
	mSkeleton(skeleton),
	mSkeleMechComp(skeleMechSomp),
	mCurrentState(nullptr)
{
}

//デストラクタ
AnimationControllerComponent::~AnimationControllerComponent()
{
	for (auto it = mStateMap.begin(); it != mStateMap.end(); it++)
	{
		if( it->second)
			delete it->second;
	}
	mStateMap.clear();
}

//初期化処理
void AnimationControllerComponent::Start()
{
	Component::Start();
}

//更新処理
void AnimationControllerComponent::Update(float deltaTime)
{
	Component::Update(deltaTime);

	if (mCurrentState)
	{
		mCurrentState->Update(deltaTime);
	}
}


void AnimationControllerComponent::ChangeState(const std::string& name)
{
	// First exit the current state
	if (mCurrentState)
	{
		mCurrentState->OnExit();
	}

	// Try to find the new state from the map
	auto iter = mStateMap.find(name);
	if (iter != mStateMap.end())
	{
		mCurrentState = iter->second;
		// We're entering the new state
		mCurrentState->OnEnter();
	}
	else
	{
		//SDL_Log("Could not find AIState %s in state map", name.c_str());
		mCurrentState = nullptr;
	}
}

void AnimationControllerComponent::RegisterState(AnimationStateMachine* state)
{
	mStateMap.emplace(state->GetName(), state);
}
