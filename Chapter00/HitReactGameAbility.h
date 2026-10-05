#pragma once
#include "GameEngineJEC.h"

/**
 * @brief ダメージを受けたときのリアクション用 Ability
 */
class HitReactGameAbility : public GameplayAbility
{
public:
    HitReactGameAbility()
    {
		// このAbilityを表すタグ
        TriggerTags.AddTag("Event.Hit");
		// 所持していると発動できないタグ
        this->ActivationBlockedTags.AddTag("State.Stunned");
    }

	/// 発動処理
    void ActivateAbility(const GameplayEventData* e) override
    {
		// 発動時のログ出力
        std::printf("[HitReactAbility] 発動 damage:%0.1f\n", e ? e->EventMagnitude : 0.f);
        EndAbility();
    }
};