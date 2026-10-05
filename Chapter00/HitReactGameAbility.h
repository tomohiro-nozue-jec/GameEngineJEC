#pragma once
#include "GameEngineJEC.h"

/**
 * @brief GameplayEvent "Event.Hit" で自動発動するテスト用Ability
 */
class HitReactGameAbility : public GameplayAbility
{
public:
    HitReactGameAbility()
    {
        TriggerTags.AddTag("Event.Hit");   // イベントでの発動タグ
        BlockTags.AddTag("State.Stunned"); // 付与中は発動しない
    }

    void ActivateFromEvent(const GameplayEventData& e) override
    {
        std::printf("[HitReactAbility] 発動 damage:%0.1f\n", e.EventMagnitude);
    }
};