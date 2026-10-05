#pragma once
#include "GameEngineJec.h"

/**
 * @brief ジャンプ処理 Ability (UE5風: ASC参照で遅延情報取得 + CooldownTag)
 */
class JumpGameAbility : public GameplayAbility
{
public:
    /**
     * @brief コンストラクタ（ASCを受け取り、所有Actor/MoveComponentは必要時に取得）
     * @param asc AbilitySystemComponent 参照
     */
    explicit JumpGameAbility(AbilitySystemComponent* asc)
        : mASC(asc)
    {
        AbilityTags.AddTag("Ability.Movement.Jump"); // TagContainer::AddTagで内部的にRegister
        RequiredTags.AddTag("State.CanAct");
        BlockTags.AddTag("State.Stunned");
        mCooldownTag = TagManager::Get().RegisterTag("Cooldown.Ability.Jump");
        mOwner = mASC ? mASC->GetOwner() : nullptr;
        mCMC   = mOwner ? mOwner->GetComponent<CharacterMoveComponent>() : nullptr;
    }

	/// @brief クールダウン秒数
    float CooldownSeconds{ 3.f }; /**< クールダウン秒数 */

	/// @brief Ability発動可否判定
    bool CanActivate(const TagContainer& ownerTags) const override
    {
        if (!GameplayAbility::CanActivate(ownerTags)) return false;
        if (!mASC) return false;
        // クールダウンタグ所持中は不可
        if (mCooldownTag.IsValid() && mASC->GetOwnedTags().HasTag(mCooldownTag)) return false;
        // MoveComponentが未取得なら再取得試行
        if (!mCMC && mASC) { const_cast<JumpGameAbility*>(this)->TryResolveComponents(); }
        if (!mCMC || !mCMC->OnGround()) return false;
        return true;
    }

	/// @brief Ability発動時の処理
    void Activate() override
    {
        if (!mASC) return;
        if (!mCMC) TryResolveComponents();
        if (!mCMC || !mCMC->OnGround()) return;

        mCMC->ApplyImpulse(Vector3(0.f, 0.f, 600.f));
        std::printf("JumpAbility Activate: impulse applied\n");

        GameplayEffectSpec spec;
        spec.Cooldown    = CooldownSeconds;
        spec.CooldownTag = mCooldownTag;
        GameplayEffect ge(spec);
        mASC->ApplyEffect(ge);
    }

private:
	/// @brief 所有ActorとMoveComponentを再取得する
    void TryResolveComponents()
    {
        mOwner = mASC ? mASC->GetOwner() : nullptr;
        mCMC   = mOwner ? mOwner->GetComponent<CharacterMoveComponent>() : nullptr;
    }

    AbilitySystemComponent* mASC{ nullptr }; /**< 所有 ASC */
    Actor* mOwner{ nullptr };                /**< 所有 Actor */
    CharacterMoveComponent* mCMC{ nullptr }; /**< 移動コンポーネント */
    GameplayTag mCooldownTag{ GameplayTag::Invalid() }; /**< ジャンプ用CDタグ */
};