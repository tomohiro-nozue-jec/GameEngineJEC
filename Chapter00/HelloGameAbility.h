#pragma once
#include "GameEngineJec.h"

/**
 * @brief MP消費＋クールダウン付き Ability (Hello) 固定属性ID
 */
class HelloAbility : public GameplayAbility
{
public:
    explicit HelloAbility(AbilitySystemComponent* asc) : mASC(asc)
    {
        AbilityTags.AddTag("Ability.Movement.Hello");
        RequiredTags.AddTag("State.CanAct");
        BlockTags.AddTag("State.Stunned");
        mCooldownTag = TagManager::Get().RegisterTag("Cooldown.Magic.Hello");
    }
    explicit HelloAbility(Actor* owner) : HelloAbility(owner ? owner->GetComponent<AbilitySystemComponent>() : nullptr) {}

    float ManaCost{10.0f};
    float CooldownSeconds{1.5f};

    bool CanActivate(const TagContainer& ownerTags) const override
    {
        if (!GameplayAbility::CanActivate(ownerTags)) return false;
        if (!mASC) return false;
        if (mCooldownTag.IsValid() && mASC->GetOwnedTags().HasTag(mCooldownTag)) return false;
        const IAttributeSet* attrs = mASC->GetAttributeSet();
        if (!attrs) return false;
        if (attrs->Get(PlayerAttributeSet::Attr_MP) < ManaCost) return false;

        return true;
    }

    void Activate() override
    {
        if (!mASC) return;
        GameplayEffectSpec spec;
        spec.Modifiers.push_back({ PlayerAttributeSet::Attr_MP, GEAttributeOp::Add, -ManaCost });
        spec.Cooldown = CooldownSeconds;
        spec.CooldownTag = mCooldownTag;
        GameplayEffect ge(spec);
        if (mASC->ApplyEffect(ge))
        {
            std::printf("こんにちは１(Activate) MP:%0.1f MPCost:%0.1f CD:%0.1fs\n", mASC->GetAttributeSet()->Get(PlayerAttributeSet::Attr_MP),ManaCost, CooldownSeconds);
        }
    }

private:
    AbilitySystemComponent* mASC{nullptr};
    GameplayTag mCooldownTag{GameplayTag::Invalid()};
};

/**
 * @brief MP消費＋クールダウン付き Ability (Hello2) 固定属性ID
 */
class Hello2Ability : public GameplayAbility
{
public:
    explicit Hello2Ability(AbilitySystemComponent* asc) : mASC(asc)
    {
        AbilityTags.AddTag("Ability.Movement.Hello2");
        RequiredTags.AddTag("State.CanAct");
        BlockTags.AddTag("State.Stunned");
        mCooldownTag = TagManager::Get().RegisterTag("Cooldown.Magic.Hello2");
    }
    explicit Hello2Ability(Actor* owner) : Hello2Ability(owner ? owner->GetComponent<AbilitySystemComponent>() : nullptr) {}

    float ManaCost{25.0f};
    float CooldownSeconds{3.0f};

    bool CanActivate(const TagContainer& ownerTags) const override
    {
        if (!GameplayAbility::CanActivate(ownerTags)) return false;
        if (!mASC) return false;
        if (mCooldownTag.IsValid() && mASC->GetOwnedTags().HasTag(mCooldownTag)) return false;
        const IAttributeSet* attrs = mASC->GetAttributeSet();
        if (!attrs) return false;
        if (attrs->Get(PlayerAttributeSet::Attr_MP) < ManaCost) return false;
        return true;
    }

    void Activate() override
    {
        if (!mASC) return;
        GameplayEffectSpec spec;
        spec.Modifiers.push_back({ PlayerAttributeSet::Attr_MP, GEAttributeOp::Add, -ManaCost });
        spec.Cooldown = CooldownSeconds;
        spec.CooldownTag = mCooldownTag;
        GameplayEffect ge(spec);
        if (mASC->ApplyEffect(ge))
        {
            std::printf("こんにちは２(Activate) MP:%0.1f MPCost:%0.1f CD:%0.1fs\n", mASC->GetAttributeSet()->Get(PlayerAttributeSet::Attr_MP), ManaCost, CooldownSeconds);
        }
    }

private:
    AbilitySystemComponent* mASC{nullptr};
    GameplayTag mCooldownTag{GameplayTag::Invalid()};
};