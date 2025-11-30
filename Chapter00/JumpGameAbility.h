#pragma once
#include "GameEngineJec.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "TagManager.h"

/**
 * @brief ジャンプ処理を行う Ability（CooldownTag を使用）
 */
class JumpGameAbility : public GameplayAbility
{
public:
    explicit JumpGameAbility(Actor* owner)
        : mOwner(owner)
    {
        // 機能識別タグ
        AbilityTags.AddTag("Ability.Movement.Jump");
        // 必須タグ（行動可能）
        RequiredTags.AddTag("State.CanAct");
        // 発動禁止タグ（スタンなど）
        BlockTags.AddTag("State.Stunned");

        mMove = mOwner ? mOwner->GetComponent<CharacterMoveComponent>() : nullptr;
        mASC  = mOwner ? mOwner->GetComponent<AbilitySystemComponent>() : nullptr;

        // ジャンプ用クールダウンタグ（未登録なら登録）
        mCooldownTag = TagManager::Get().RegisterTag("Cooldown.Ability.Jump");
    }

    // 公開設定：クールダウン秒数
    float CooldownSeconds{ 3.f };

    bool CanActivate(const TagContainer& ownerTags) const override
    {
        // 基本タグ判定（Required/Blocked）
        if (!GameplayAbility::CanActivate(ownerTags)) return false;

        // クールダウン中なら不可（ASCの所持タグにあるか）
        if (mASC && mCooldownTag.IsValid() && mASC->GetOwnedTags().HasTag(mCooldownTag)) return false;

        // 地面にいるか
        if (!mMove || !mMove->OnGround()) return false;

        return true;
    }

    void Activate() override
    {
        if (!mMove || !mASC) return;

        // 実際のジャンプ
        if (mMove->OnGround())
        {
            mMove->ApplyImpulse(Vector3(0.f, 0.f, 600.f));
            std::printf("JumpAbility Activate: impulse applied\n");

            // クールダウンGEを適用（タグ付与とタイマーはASCに集約）
            GameplayEffectSpec spec;
            spec.Cooldown   = CooldownSeconds;
            spec.CooldownTag = mCooldownTag;
            // ジャンプは属性変更しないので Modifiers は空のまま
            // 必要なら Required/BlockedTags を設定可能

            GameplayEffect ge(spec);
            mASC->ApplyEffect(ge);
        }
    }

private:
    Actor* mOwner{ nullptr };
    CharacterMoveComponent* mMove{ nullptr };
    AbilitySystemComponent* mASC{ nullptr };

    GameplayTag mCooldownTag{ GameplayTag::Invalid() };
};