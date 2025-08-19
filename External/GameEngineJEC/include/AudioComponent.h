// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"
#include "SoundEvent.h"
#include <vector>
#include <string>

/**
 * @brief オーディオ再生用コンポーネント
 */
class AudioComponent : public Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner アクターインスタンスのポインタ
     * @param updateOrder 更新処理の優先順位
     */
    AudioComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    ~AudioComponent() override;

    /**
     * @brief 更新処理
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime) override;

    /**
     * @brief ワールド変換更新時の処理
     */
    void OnUpdateWorldTransform() override;

    /**
     * @brief サウンドイベント再生
     * @param name イベント名
     * @return サウンドイベント
     */
    SoundEvent PlayEvent(const std::string& name);

    /**
     * @brief 全てのイベントを停止
     */
    void StopAllEvents();

protected:
    /**
     * @brief 2Dサウンドイベントリスト
     */
    std::vector<SoundEvent> mEvents2D;

    /**
     * @brief 3Dサウンドイベントリスト
     */
    std::vector<SoundEvent> mEvents3D;
};
