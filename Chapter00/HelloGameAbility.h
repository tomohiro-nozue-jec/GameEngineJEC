#pragma once
#include "GameEngineJEC.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "TagManager.h"

/**
 * @brief MP消費＋クールダウン付きのテスト用Ability (Hello)
 */
class HelloAbility : public GameplayAbility
{
public:
    explicit HelloAbility(AbilitySystemComponent* asc)
        : mASC(asc)
    {
        AbilityTags.AddTag("Ability.Test.Hello");
        RequiredTags.AddTag("State.CanAct");
        BlockTags.AddTag("State.Stunned");
        mCooldownTag = TagManager::Get().RegisterTag("Cooldown.Magic.Hello");
    }

    float ManaCost{ 10.0f };
    float CooldownSeconds{ 1.5f };

    bool CanActivate(const TagContainer& ownerTags) const override
    {
        if (!GameplayAbility::CanActivate(ownerTags)) return false;
        if (!mASC) return false;
        // クールダウン中は不可
        if (mCooldownTag.IsValid() && mASC->GetOwnedTags().HasTag(mCooldownTag)) return false;
        // MPチェック
        auto* mp = mASC->GetAttributeSet().GetByName("MP");
        if (!mp || mp->Current < ManaCost) return false;
        return true;
    }

    void Activate() override
    {
        if (!mASC) return;
        // MP消費＋クールダウンGE
        GameplayEffectSpec spec;
        spec.Modifiers.push_back({ "MP", GEAttributeOp::Add, -ManaCost });
        spec.Cooldown = CooldownSeconds;
        spec.CooldownTag = mCooldownTag;
        GameplayEffect ge(spec);
        if (mASC->ApplyEffect(ge))
        {
            std::printf("こんにちは (Activate) MP:%0.1f CD:%0.1fs\n", ManaCost, CooldownSeconds);
        }
        else
        {
            std::printf("HelloAbility: コスト/クールダウンで失敗\n");
        }
    }

private:
    AbilitySystemComponent* mASC{ nullptr };
    GameplayTag mCooldownTag{ GameplayTag::Invalid() };
};

/**
 * @brief MP消費＋クールダウン付きのテスト用Ability (Hello2)
 */
class Hello2Ability : public GameplayAbility
{
public:
    explicit Hello2Ability(AbilitySystemComponent* asc)
        : mASC(asc)
    {
        AbilityTags.AddTag("Ability.Test.Hello2");
        RequiredTags.AddTag("State.CanAct");
        BlockTags.AddTag("State.Stunned");
        mCooldownTag = TagManager::Get().RegisterTag("Cooldown.Magic.Hello2");
    }

    float ManaCost{ 25.0f };
    float CooldownSeconds{ 3.0f };

    bool CanActivate(const TagContainer& ownerTags) const override
    {
        if (!GameplayAbility::CanActivate(ownerTags)) return false;
        if (!mASC) return false;
        if (mCooldownTag.IsValid() && mASC->GetOwnedTags().HasTag(mCooldownTag)) return false;
        auto* mp = mASC->GetAttributeSet().GetByName("MP");
        if (!mp || mp->Current < ManaCost) return false;
        return true;
    }

    void Activate() override
    {
        if (!mASC) return;
        GameplayEffectSpec spec;
        spec.Modifiers.push_back({ "MP", GEAttributeOp::Add, -ManaCost });
        spec.Cooldown = CooldownSeconds;
        spec.CooldownTag = mCooldownTag;
        GameplayEffect ge(spec);
        if (mASC->ApplyEffect(ge))
        {
            std::printf("こんにちは2 (Activate) MP:%0.1f CD:%0.1fs\n", ManaCost, CooldownSeconds);
        }
        else
        {
            std::printf("Hello2Ability: コスト/クールダウンで失敗\n");
        }
    }

private:
    AbilitySystemComponent* mASC{ nullptr };
    GameplayTag mCooldownTag{ GameplayTag::Invalid() };
};
