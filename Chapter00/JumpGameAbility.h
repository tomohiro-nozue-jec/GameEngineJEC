#pragma once
#include "GameEngineJec.h"

/**
 * @brief ジャンプ処理を行う Ability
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

        // 必要なら初期化
        mMove = mOwner ? mOwner->GetComponent<CharacterMoveComponent>() : nullptr;
    }

    bool CanActivate(const TagContainer& ownerTags) const override
    {
        // 既存のタグ条件 + 地面にいるか
        if (!GameplayAbility::CanActivate(ownerTags)) return false;
        if (!mMove || !mMove->OnGround()) return false;
        return true;
    }

    void Activate() override
    {
        if (mMove && mMove->OnGround())
        {
            mMove->ApplyImpulse(Vector3(0.f, 0.f, 600.f));
            std::printf("JumpAbility Activate: impulse applied\\n");
        }
    }

private:
    Actor* mOwner{ nullptr };
    CharacterMoveComponent* mMove{ nullptr };
};