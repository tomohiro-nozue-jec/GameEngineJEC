// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Actor.h"
#include "Skeleton.h"
#include "SkeletalMeshComponent.h"
#include "StateMachine.h"
#include "StateMachineControllerComponent.h"
#include "AIControllerActor.h"
#include <SDL/SDL_log.h>

/**
 * @brief ステートマシン制御コンポーネントのコンストラクタ
 */
StateMachineControllerComponent::StateMachineControllerComponent(Actor* owner, int updateOrder)
    : Component(owner, updateOrder)
    , mCurrentState(nullptr)
    , mChangeStateNameAtStart("DumyState")
{
}

/**
 * @brief 初期化処理
 */
void StateMachineControllerComponent::Start()
{
    if (mChangeStateNameAtStart.compare("DumyState") != 0)
        ChangeState(mChangeStateNameAtStart);
}

/**
 * @brief 更新処理
 */
void StateMachineControllerComponent::Update(float deltaTime)
{
    if (!(static_cast<AIControllerActor*>(mOwner))->GetPawn()) return;

    if (mCurrentState)
    {
        mCurrentState->Update(deltaTime);
    }
}

/**
 * @brief ステート変更
 */
int StateMachineControllerComponent::ChangeState(const std::string& name)
{
    if (mChangeStateNameAtStart.compare("DumyState") == 0)
    {
        mChangeStateNameAtStart = name;
        return 0;
    }

    if (mCurrentState)
        mCurrentState->OnExit();

    auto iter = mStateMap.find(name);
    if (iter != mStateMap.end())
    {
        mCurrentState = iter->second;
        mCurrentState->OnEnter();
        return 0;
    }
    else
    {
        SDL_Log("Could not find AIState %s in state map", name.c_str());
        mCurrentState = nullptr;
    }
    return -1;
}

/**
 * @brief ステート登録
 */
void StateMachineControllerComponent::RegisterState(StateMachine* state)
{
    mStateMap.emplace(state->GetName(), state);
}

/**
 * @brief デストラクタ
 */
StateMachineControllerComponent::~StateMachineControllerComponent()
{
    for (auto it = mStateMap.begin(); it != mStateMap.end(); it++)
    {
        if (it->second)
            delete it->second;
    }
    mStateMap.clear();
}
