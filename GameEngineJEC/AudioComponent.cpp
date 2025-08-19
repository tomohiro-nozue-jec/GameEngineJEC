// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "AudioComponent.h"
#include "Actor.h"
#include "Game.h"
#include "AudioSystem.h"

/**
 * @brief オーディオコンポーネントのコンストラクタ
 */
AudioComponent::AudioComponent(Actor* owner, int updateOrder)
    : Component(owner, updateOrder)
{
}

/**
 * @brief デストラクタ
 */
AudioComponent::~AudioComponent()
{
    StopAllEvents();
}

/**
 * @brief 更新処理
 */
void AudioComponent::Update(float deltaTime)
{
    // Remove invalid 2D events
    auto iter = mEvents2D.begin();
    while (iter != mEvents2D.end())
    {
        if (!iter->IsValid())
        {
            iter = mEvents2D.erase(iter);
        }
        else
        {
            ++iter;
        }
    }

    // Remove invalid 3D events
    iter = mEvents3D.begin();
    while (iter != mEvents3D.end())
    {
        if (!iter->IsValid())
        {
            iter = mEvents3D.erase(iter);
        }
        else
        {
            ++iter;
        }
    }
}

/**
 * @brief ワールド変換更新時の処理
 */
void AudioComponent::OnUpdateWorldTransform()
{
    // Update 3D events' world transforms
    Matrix4 world = mOwner->GetWorldTransform();
    for (auto& event : mEvents3D)
    {
        if (event.IsValid())
        {
            event.Set3DAttributes(world);
        }
    }
}

/**
 * @brief サウンドイベント再生
 */
SoundEvent AudioComponent::PlayEvent(const std::string& name)
{
    SoundEvent e = mOwner->GetGame()->GetAudioSystem()->PlayEvent(name);
    // Is this 2D or 3D?
    if (e.Is3D())
    {
        mEvents3D.emplace_back(e);
        // Set initial 3D attributes
        e.Set3DAttributes(mOwner->GetWorldTransform());
    }
    else
    {
        mEvents2D.emplace_back(e);
    }
    return e;
}

/**
 * @brief 全サウンドイベント停止
 */
void AudioComponent::StopAllEvents()
{
    // Stop all sounds
    for (auto& e : mEvents2D)
    {
        e.Stop();
    }
    for (auto& e : mEvents3D)
    {
        e.Stop();
    }
    // Clear events
    mEvents2D.clear();
    mEvents3D.clear();
}
