#pragma once
#include <functional>
#include "TagContainer.h"
#include "GameplayEventData.h"

/**
 * @file GameplayAbility.h
 * @brief 最小構成のGameplayAbility基底クラス
 */
class GameplayAbility
{
public:
    using ActivateFunc = std::function<void()>; /**< 発動時コールバック */

    GameplayAbility() = default;
    explicit GameplayAbility(ActivateFunc func) : mActivateFunc(std::move(func)) {}

    TagContainer AbilityTags;   /**< このAbilityを表す/付与するタグ */
    TagContainer BlockTags;     /**< 所持していると発動がブロックされるタグ */
    TagContainer RequiredTags;  /**< 発動に必須となる所持タグ群（全て必要） */
    TagContainer TriggerTags;   /**< GameplayEvent で自動発動するイベントタグ */

    /**
     * @brief 発動可否判定
     * 1. RequiredTags を全て所持しているか
     * 2. BlockTags を一つも所持していないか
     */
    virtual bool CanActivate(const TagContainer& ownerTags) const
    {
        if (!ownerTags.HasAll(RequiredTags)) return false;
        if (ownerTags.HasAny(BlockTags)) return false;
        return true;
    }

    /**
     * @brief 発動処理（コールバックがあれば呼ぶ）
     */
    virtual void Activate()
    {
        if (mActivateFunc) mActivateFunc();
    }

    /**
     * @brief GameplayEvent による発動（UE5: ActivateAbilityFromEvent 相当）
     * 既定では Activate() を呼ぶ。ペイロードが必要なAbilityはオーバーライドする。
     */
    virtual void ActivateFromEvent(const GameplayEventData& /*eventData*/)
    {
        Activate();
    }

    /**
     * @brief フレーム毎更新（必要なAbilityのみ）
     */
    virtual void Update(float /*deltaTime*/) {}

    /** @brief 発動コールバックを設定 */
    void SetActivateFunc(ActivateFunc func) { mActivateFunc = std::move(func); }

    virtual ~GameplayAbility() = default;

private:
    ActivateFunc mActivateFunc; /**< 発動時に呼ばれるコールバック */
};