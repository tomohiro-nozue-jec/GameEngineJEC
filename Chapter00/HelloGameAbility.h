#pragma once
#include "Component.h"
#include "GameEngineJec.h"

/**
 * @brief MP消費＋クールダウン付き Ability (Hello) UE5風: ASC注入 + 遅延取得
 */
class HelloAbility : public GameplayAbility
{
public: 
    explicit HelloAbility(AbilitySystemComponent* asc) : mASC(asc)
    {
        // Abilityタグを検索用に設定し、TagManagerにも登録（UE5のタグ事前登録に倣う）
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
        // クールダウン中
        if (mCooldownTag.IsValid() && mASC->GetOwnedTags().HasTag(mCooldownTag)) return false;
        // MP確認
        auto* mp = mASC->GetAttributeSet().GetByName("MP");
        if (!mp || mp->Current < ManaCost) return false;
        return true;
    }

    void Activate() override
    {
        if (!mASC) return;
        GameplayEffectSpec spec;
        spec.Modifiers.push_back({"MP", GEAttributeOp::Add, -ManaCost});
        spec.Cooldown = CooldownSeconds;
        spec.CooldownTag = mCooldownTag;
        GameplayEffect ge(spec);
        if (mASC->ApplyEffect(ge))
        {
            std::printf("こんにちは (Activate) MP:%0.1f CD:%0.1fs\n", ManaCost, CooldownSeconds);
        }
    }

private:
    AbilitySystemComponent* mASC{nullptr};
    GameplayTag mCooldownTag{GameplayTag::Invalid()};
};

/**
 * @brief MP消費＋クールダウン付き Ability (Hello2) UE5風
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
        auto* mp = mASC->GetAttributeSet().GetByName("MP");
        if (!mp || mp->Current < ManaCost) return false;
        return true;
    }

    void Activate() override
    {
        if (!mASC) return;
        GameplayEffectSpec spec;
        spec.Modifiers.push_back({"MP", GEAttributeOp::Add, -ManaCost});
        spec.Cooldown = CooldownSeconds;
        spec.CooldownTag = mCooldownTag;
        GameplayEffect ge(spec);
        if (mASC->ApplyEffect(ge))
        {
            std::printf("こんにちは2 (Activate) MP:%0.1f CD:%0.1fs\n", ManaCost, CooldownSeconds);
        }
    }

private:
    AbilitySystemComponent* mASC{nullptr};
    GameplayTag mCooldownTag{GameplayTag::Invalid()};
};

/**
 * @brief 発射 Ability （ASC経由／遅延取得に統一 + 旧Actor*互換）
 */
class FireGameAbility : public GameplayAbility
{
public:
    explicit FireGameAbility(AbilitySystemComponent* asc) : mASC(asc)
    {
        AbilityTags.AddTag("Ability.Movement.Fire");

        RequiredTags.AddTag("State.CanAct");
        BlockTags.AddTag("State.Stunned");
        mCooldownTag = TagManager::Get().RegisterTag("Cooldown.Ability.Fire");
        TryResolveComponents();
    }

    float CooldownSeconds{1.f};

    bool CanActivate(const TagContainer& ownerTags) const override
    {
        if (!GameplayAbility::CanActivate(ownerTags)) return false;
        if (!mASC) return false;
        if (mCooldownTag.IsValid() && mASC->GetOwnedTags().HasTag(mCooldownTag)) return false;
        if (!mCMC) { const_cast<FireGameAbility*>(this)->TryResolveComponents(); }
        if (!mCMC || !mCMC->OnGround()) return false;
        return true;
    }

    void Activate() override
    {
        if (!mASC) return;
        if (!mCMC) TryResolveComponents();
        if (!mCMC) return;
        auto* owner = mCMC->GetOwner();
        if (owner)
        {
            auto vec = owner->GetForward();
            auto pos = owner->GetPosition();
            auto a = owner->GetGame()->SpawnActor<SphereActor>();
            a->SetPosition(pos + vec * 100.f);
            a->SetScale(50.f);
            a->CreateComponent<SelfKillTimerComponent>();
            auto scm = a->CreateComponent<SphereColliderComponent>();
            scm->InitCollisionObject(Vector3::Zero, 25.f);
            scm->SetFriction(0.9f);
            auto rb  = a->CreateComponent<RigidBodyComponent>();
            rb->SetLinearVelocity(mCMC->GetLinearVelocity());
            rb->ApplyForce(vec * 1000000.f);
        }
        GameplayEffectSpec spec; spec.Cooldown = CooldownSeconds; spec.CooldownTag = mCooldownTag; GameplayEffect ge(spec); mASC->ApplyEffect(ge);
    }

private:
    void TryResolveComponents()
    {
        Actor* owner = mASC ? mASC->GetOwner() : nullptr;
        mCMC = owner ? owner->GetComponent<CharacterMoveComponent>() : nullptr;
    }

    AbilitySystemComponent* mASC{nullptr};
    CharacterMoveComponent* mCMC{nullptr};
    GameplayTag mCooldownTag{GameplayTag::Invalid()};
};