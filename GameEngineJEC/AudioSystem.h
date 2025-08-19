// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <unordered_map>
#include <string>
#include "SoundEvent.h"
#include "JecMath.h"

// Forward declarations to avoid including FMOD header
namespace FMOD
{
    class System;
    namespace Studio
    {
        class Bank;
        class EventDescription;
        class EventInstance;
        class System;
        class Bus;
    };
};

/**
 * @brief FMODベースのオーディオシステム
 */
class AudioSystem
{
public:
    /**
     * @brief コンストラクタ
     * @param game 親Gameインスタンス
     */
    AudioSystem(class Game* game);
    /**
     * @brief デストラクタ
     */
    ~AudioSystem();

    /**
     * @brief 初期化
     */
    bool Initialize();
    /**
     * @brief 終了処理
     */
    void Shutdown();

    /**
     * @brief バンクのロード
     * @param name バンク名
     */
    void LoadBank(const std::string& name);
    /**
     * @brief バンクのアンロード
     * @param name バンク名
     */
    void UnloadBank(const std::string& name);
    /**
     * @brief 全バンクのアンロード
     */
    void UnloadAllBanks();

    /**
     * @brief サウンドイベント再生
     * @param name イベント名
     * @return サウンドイベント
     */
    SoundEvent PlayEvent(const std::string& name);

    /**
     * @brief 更新処理
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime);

    /**
     * @brief リスナー行列の設定（3D音響用）
     * @param viewMatrix ビュー行列
     */
    void SetListener(const Matrix4& viewMatrix);

    // バス制御
    float GetBusVolume(const std::string& name) const;
    bool GetBusPaused(const std::string& name) const;
    void SetBusVolume(const std::string& name, float volume);
    void SetBusPaused(const std::string& name, bool pause);

protected:
    friend class SoundEvent;
    FMOD::Studio::EventInstance* GetEventInstance(unsigned int id);

private:
    /** @brief 次に割り当てるイベントID */
    static unsigned int sNextID;

    /** @brief 親Gameインスタンス */
    class Game* mGame;
    /** @brief ロード済みバンク */
    std::unordered_map<std::string, FMOD::Studio::Bank*> mBanks;
    /** @brief イベント名→EventDescription */
    std::unordered_map<std::string, FMOD::Studio::EventDescription*> mEvents;
    /** @brief イベントID→EventInstance */
    std::unordered_map<unsigned int, FMOD::Studio::EventInstance*> mEventInstances;
    /** @brief バス名→Bus */
    std::unordered_map<std::string, FMOD::Studio::Bus*> mBuses;
    /** @brief FMOD Studioシステム */
    FMOD::Studio::System* mSystem;
    /** @brief FMOD Low-levelシステム */
    FMOD::System* mLowLevelSystem;
};
