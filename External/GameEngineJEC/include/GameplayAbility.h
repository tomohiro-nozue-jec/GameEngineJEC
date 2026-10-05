#pragma once
#include <cstdint>
#include <string>
#include "TagContainer.h"
#include "GameplayEffect.h"
#include "GameplayEventData.h"

class AbilitySystemComponent;

/**
 * @file GameplayAbility.h
 * @brief GameplayAbility 基底クラス（UE5: UGameplayAbility 簡易版）
 */
class GameplayAbility
{
public:
    GameplayAbility() = default;
    virtual ~GameplayAbility() = default;

    // --- Tags ---
    TagContainer AbilityTags;              /**< このAbilityを表すタグ */
    TagContainer ActivationRequiredTags;   /**< 発動に必須となる所持タグ（全て必要） */
    TagContainer ActivationBlockedTags;    /**< 所持していると発動できないタグ */
    TagContainer TriggerTags;              /**< GameplayEvent で自動発動するイベントタグ */

    // --- Cost / Cooldown（UE5: CostGameplayEffectClass / CooldownGameplayEffectClass 相当） ---
    GameplayEffectSpec CostEffect;         /**< 発動時に適用するコスト */
    GameplayEffectSpec CooldownEffect;     /**< 発動時に適用するクールダウン */

    /** @brief コストを設定する（属性を amount だけ減らす） */
    void SetCost(uint32_t attr, float amount)
    {
        CostEffect.Modifiers.push_back({ attr, GEAttributeOp::Add, -amount });
    }
    /** @brief クールダウンを設定する */
    void SetCooldown(const std::string& tagPath, float seconds)
    {
        CooldownEffect.CooldownTag = TagManager::Get().RegisterTag(tagPath);
        CooldownEffect.Cooldown = seconds;
    }

    // --- Lifecycle ---
    /** @brief 発動可否（タグ・クールダウン・コスト・多重発動） */
    virtual bool CanActivateAbility() const;
    /** @brief コストが足りているか */
    virtual bool CheckCost() const;
    /** @brief クールダウン中でないか */
    virtual bool CheckCooldown() const;

    /**
     * @brief 発動処理（UE5: ActivateAbility）
     * @param triggerEventData GameplayEvent 経由の場合のみ非 null
     * 処理の最後で必ず EndAbility() を呼ぶこと
     */
    virtual void ActivateAbility(const GameplayEventData* triggerEventData) = 0;

    /** @brief コストとクールダウンを確定する（UE5: CommitAbility） */
    virtual bool CommitAbility();
    virtual void ApplyCost();
    virtual void ApplyCooldown();

    /** @brief 終了処理（UE5: EndAbility） */
    virtual void EndAbility() { mIsActive = false; }

    /** @brief フレーム毎更新（発動中のみ呼ばれる） */
    virtual void Update(float /*deltaTime*/) {}

    bool IsActive() const { return mIsActive; }
    AbilitySystemComponent* GetAbilitySystemComponent() const { return mASC; }

private:
    friend class AbilitySystemComponent;
    AbilitySystemComponent* mASC{ nullptr }; /**< ASC が設定する */
    bool mIsActive{ false };                 /**< 発動中フラグ */
};