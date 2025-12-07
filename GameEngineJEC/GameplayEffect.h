#pragma once
#include <cstdint>
#include <string>
#include <functional>
#include <vector>
#include "TagManager.h"
#include "TagContainer.h"

struct GameplayEffectContext
{
    void* SourceObject{nullptr};
};

#ifndef GE_ATTRIBUTE_ENUMS_DEFINED
#define GE_ATTRIBUTE_ENUMS_DEFINED
enum class GEAttributeOp : uint8_t { Add, Multiply, Override };
enum class GEAttributeId : uint8_t { None = 0, MP, MaxMP, HP, MaxHP };
#endif

struct GEAttributeModifier
{
    GEAttributeId Attr{GEAttributeId::None};
    GEAttributeOp Op{GEAttributeOp::Add};
    float Magnitude{0.0f};
};

struct GameplayEffectSpec
{
    float Cooldown{0.0f};
    GameplayTag CooldownTag{ GameplayTag::Invalid() };
    std::vector<GEAttributeModifier> Modifiers;
    TagContainer RequiredTags;
    TagContainer BlockedTags;
    float Duration{0.0f};
};

class GameplayEffect
{
public:
    explicit GameplayEffect(const GameplayEffectSpec& spec) : mSpec(spec) {}
    bool Evaluate(const TagContainer& ownerTags, std::vector<GEAttributeModifier>& outModifiers) const
    {
        if (!ownerTags.HasAll(mSpec.RequiredTags)) return false;
        if (ownerTags.HasAny(mSpec.BlockedTags)) return false;
        if (mSpec.CooldownTag.IsValid() && ownerTags.HasTag(mSpec.CooldownTag)) return false;
        outModifiers = mSpec.Modifiers;
        return true;
    }
    const GameplayEffectSpec& GetSpec() const { return mSpec; }
private:
    GameplayEffectSpec mSpec;
};
