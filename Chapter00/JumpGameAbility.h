#pragma once
#include "GameEngineJec.h"

/**
 * @brief ジャンプ Ability
 */
class JumpGameAbility : public GameplayAbility
{
public:
    JumpGameAbility()
    {
		// このAbilityを表すタグ
        AbilityTags.AddTag("Ability.Movement.Jump");
		// 発動に必須となる所持タグ（全て必要）
        ActivationRequiredTags.AddTag("State.CanAct");
		// 所持していると発動できないタグ
        ActivationBlockedTags.AddTag("State.Stunned");
		// クールダウンを設定する
        SetCooldown("Cooldown.Ability.Jump", 3.f);
    }

    bool CanActivateAbility() const override
    {
		// まずは基底クラスの CanActivateAbility() を呼ぶ
        if (!GameplayAbility::CanActivateAbility()) return false;
        auto* cmc = GetMoveComponent();
		// キャラクターが地面に接地している場合のみ発動可能
        return cmc && cmc->OnGround();
    }

	///  発動処理
    void ActivateAbility(const GameplayEventData*) override
    {
        auto* cmc = GetMoveComponent();
		//  キャラクター移動コンポーネントが存在し、コストとクールダウンを確定できる場合のみジャンプ処理を行う
        if (cmc && CommitAbility())
        {
			//  ジャンプのインパルスを加える
            cmc->ApplyImpulse(Vector3(0.f, 0.f, 600.f));
            std::printf("JumpAbility Activate: impulse applied\n");
        }
		//  発動処理が終わったら必ず EndAbility() を呼ぶ
        EndAbility();
    }

private:
    CharacterMoveComponent* GetMoveComponent() const
    {
        auto* asc = GetAbilitySystemComponent();
        Actor* owner = asc ? asc->GetOwner() : nullptr;
        return owner ? owner->GetComponent<CharacterMoveComponent>() : nullptr;
    }
};