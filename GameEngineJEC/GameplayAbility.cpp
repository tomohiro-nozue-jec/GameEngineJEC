#include "GameplayAbility.h"
#include "AbilitySystemComponent.h"

bool GameplayAbility::CanActivateAbility() const
{
    if (!mASC || mIsActive) return false;

    const TagContainer& owned = mASC->GetOwnedTags();
    if (!owned.HasAll(ActivationRequiredTags)) return false;
    if (owned.HasAny(ActivationBlockedTags)) return false;

    return CheckCooldown() && CheckCost();
}

bool GameplayAbility::CheckCost() const
{
    if (!mASC) return false;
    const IAttributeSet* attrs = mASC->GetAttributeSet();
    for (const auto& mod : CostEffect.Modifiers)
    {
        if (mod.Op != GEAttributeOp::Add) continue;
        if (!attrs) return false;
        if (attrs->Get(mod.Attr) + mod.Magnitude < 0.0f) return false;
    }
    return true;
}

bool GameplayAbility::CheckCooldown() const
{
    if (!mASC) return false;
    const GameplayTag& tag = CooldownEffect.CooldownTag;
    return !(tag.IsValid() && mASC->GetOwnedTags().HasTag(tag));
}

bool GameplayAbility::CommitAbility()
{
    if (!mASC || !CheckCooldown() || !CheckCost()) return false;
    ApplyCost();
    ApplyCooldown();
    return true;
}

void GameplayAbility::ApplyCost()
{
    if (mASC && !CostEffect.Modifiers.empty())
        mASC->ApplyEffect(GameplayEffect(CostEffect));
}

void GameplayAbility::ApplyCooldown()
{
    if (mASC && CooldownEffect.CooldownTag.IsValid() && CooldownEffect.Cooldown > 0.0f)
        mASC->ApplyEffect(GameplayEffect(CooldownEffect));
}