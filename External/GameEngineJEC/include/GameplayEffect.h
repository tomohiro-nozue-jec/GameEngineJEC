#pragma once
#include <cstdint>
#include <string>
#include <functional>
#include <vector>
#include "TagManager.h"
#include "TagContainer.h"
#include "DynamicAttributeSet.h"

/**
 * @file GameplayEffect.h
 * @brief 属性変化やリキャスト（クールダウン）を表す最小のGameplayEffect (Dynamic attributes版)
 */
struct GameplayEffectContext
{
    void* SourceObject{nullptr}; /**< 付与元オブジェクト（任意） */
};

enum class GEAttributeOp : uint8_t { Add, Multiply, Override };

struct GEAttributeModifier
{
    std::string Name;   /**< 対象属性名 */
    GEAttributeOp Op{GEAttributeOp::Add};
    float Magnitude{0.0f}; /**< Add:加算, Multiply:乗算係数, Override:直接代入 */
};

struct GameplayEffectSpec
{
    // リキャスト（秒）
    float Cooldown{0.0f};
    GameplayTag CooldownTag{ GameplayTag::Invalid() }; /**< クールダウン中を表すタグ */

    // 属性変更リスト
    std::vector<GEAttributeModifier> Modifiers;

    // 必須/ブロックタグ
    TagContainer RequiredTags;
    TagContainer BlockedTags;

    float Duration{0.0f}; /**< 継続効果秒 (0なら即時) */
};

class GameplayEffect
{
public:
    explicit GameplayEffect(const GameplayEffectSpec& spec) : mSpec(spec) {}

    /** @brief 即時適用部分のみ処理 (Duration>0 の継続はASC側で管理) */
    bool ApplyInstant(TagContainer& ownerTags, DynamicAttributeSet& attributes) const
    {
        // タグ要件
        if (!ownerTags.HasAll(mSpec.RequiredTags)) return false;
        if (ownerTags.HasAny(mSpec.BlockedTags)) return false;
        if (mSpec.CooldownTag.IsValid() && ownerTags.HasTag(mSpec.CooldownTag)) return false;

        // 属性修飾
        for (const auto& mod : mSpec.Modifiers)
        {
            auto* val = attributes.GetByName(mod.Name);
            if (!val) continue; // 未登録ならスキップ（運用で事前登録推奨）
            switch (mod.Op)
            {
            case GEAttributeOp::Add:
                val->Current += mod.Magnitude;
                break;
            case GEAttributeOp::Multiply:
                val->Current *= mod.Magnitude;
                break;
            case GEAttributeOp::Override:
                val->Current = mod.Magnitude;
                break;
            }
        }

        // クールダウンタグ付与（継続管理はASC）
        if (mSpec.CooldownTag.IsValid() && mSpec.Cooldown > 0.0f)
        {
            ownerTags.AddTag(mSpec.CooldownTag);
        }
        return true;
    }

    const GameplayEffectSpec& GetSpec() const { return mSpec; }

private:
    GameplayEffectSpec mSpec;
};
