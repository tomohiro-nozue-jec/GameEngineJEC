#pragma once
#include "GameEngineJec.h"

/**
 * @brief MP消費＋クールダウン付き Ability (Hello)
 */
class HelloAbility : public GameplayAbility
{
public:
    HelloAbility()
    {
		// このAbilityを表すタグ
        AbilityTags.AddTag("Ability.Movement.Hello");
		// 発動に必須となる所持タグ（全て必要）
        ActivationRequiredTags.AddTag("State.CanAct");
		// 所持していると発動できないタグ
        ActivationBlockedTags.AddTag("State.Stunned");
		// 属性を amount だけ減らす
        SetCost(PlayerAttributeSet::Attr_MP, 10.0f);
		// クールダウンを設定する
        SetCooldown("Cooldown.Magic.Hello", 1.5f);
    }

	/// 発動処理
    void ActivateAbility(const GameplayEventData*) override
    {
		//  コストとクールダウンを確定する
        if (CommitAbility())
        {
            std::printf("こんにちは１(Activate) MP:%0.1f\n",
                GetAbilitySystemComponent()->GetAttributeSet()->Get(PlayerAttributeSet::Attr_MP));
        }
        //  
        EndAbility();
    }
};

/**
 * @brief MP消費＋クールダウン付き Ability (Hello2)
 */
class Hello2Ability : public GameplayAbility
{
public:
    Hello2Ability()
    {
        // このAbilityを表すタグ
        AbilityTags.AddTag("Ability.Movement.Hello2");
		// 発動に必須となる所持タグ（全て必要）
        ActivationRequiredTags.AddTag("State.CanAct");
		// 所持していると発動できないタグ
        ActivationBlockedTags.AddTag("State.Stunned");
		// 属性を amount だけ減らす
        SetCost(PlayerAttributeSet::Attr_MP, 25.0f);
		// クールダウンを設定する
        SetCooldown("Cooldown.Magic.Hello2", 3.0f);
    }

	/// 発動処理
    void ActivateAbility(const GameplayEventData*) override
    {
		// コストとクールダウンを確定する
        if (CommitAbility())
        {
            std::printf("こんにちは２(Activate) MP:%0.1f\n",
                GetAbilitySystemComponent()->GetAttributeSet()->Get(PlayerAttributeSet::Attr_MP));
        }
		// 発動処理の最後で必ず EndAbility() を呼ぶこと
        EndAbility();
    }
};