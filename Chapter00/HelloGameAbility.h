#pragma once
#include "GameEngineJEC.h"

/**
 * @brief 毎フレーム「こんにちは」を出力するテスト用Ability
 */
class HelloAbility : public GameplayAbility
{
public:
    HelloAbility()
    {
        // Ability識別用タグ
        AbilityTags.AddTag("Ability.Test.Hello");
        // 発動ブロック条件があれば BlockTags.AddTag("State.Stunned"); 等で設定
    }

    void Activate() override
    {
        // 発動時1回だけ出力
        std::printf("こんにちは (Activate)\n");
    }

    void Update(float /*deltaTime*/) override
    {
        // 毎フレーム出力
        //std::printf("こんにちは\n");
    }
};
