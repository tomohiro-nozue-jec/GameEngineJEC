#include "AbilitySystemComponent.h"
#include <algorithm>
#include "Actor.h"
#include "TagManager.h"

/**
 * @file AbilitySystemComponent.cpp
 * @brief ASC 実装 (Fixed Attributes + Effects + Cooldowns)
 */

GameplayAbilitySpecHandle AbilitySystemComponent::AddAbilitySpec(GameplayAbilitySpec::AbilityFactory factory, int level, GameplayTag inputTag)
{
    GameplayAbilitySpec spec;
    spec.Handle = GameplayAbilitySpecHandle{ ++mNextSpecId };
    spec.Factory = std::move(factory);
    spec.Level = level;
    spec.InputTag = inputTag;
    mSpecs.emplace_back(std::move(spec));
    EnsureInstance(mSpecs.back());
    return mSpecs.back().Handle;
}

GameplayAbility* AbilitySystemComponent::EnsureInstance(GameplayAbilitySpec& spec)
{
    if (!spec.ActiveInstance && spec.Factory)
        spec.ActiveInstance = spec.Factory();
    if (spec.ActiveInstance)
        spec.ActiveInstance->mASC = this; // friend
    return spec.ActiveInstance.get();
}

bool AbilitySystemComponent::InternalTryActivateAbility(GameplayAbilitySpec& spec, const GameplayEventData* eventData)
{
    GameplayAbility* ability = EnsureInstance(spec);
    if (!ability || !ability->CanActivateAbility()) return false;

    ability->mIsActive = true; // ActivateAbility 内で EndAbility されても整合するよう、先に立てる
    ability->ActivateAbility(eventData);
    return true;
}

bool AbilitySystemComponent::TryActivateAbilityByTag(const std::string& tagPath)
{
    const GameplayTag tag = TagManager::Get().GetTag(tagPath);
    if (!tag.IsValid()) return false;

    for (auto& s : mSpecs)
    {
        GameplayAbility* ability = EnsureInstance(s);
        if (!ability || !ability->AbilityTags.HasTag(tag)) continue;
        if (InternalTryActivateAbility(s, nullptr)) return true;
    }
    return false;
}

void AbilitySystemComponent::Update(float deltaTime)
{
    Component::Update(deltaTime);
    UpdateCooldowns(deltaTime);
    for (auto& spec : mSpecs)
    {
        if (spec.ActiveInstance && spec.ActiveInstance->IsActive())
            spec.ActiveInstance->Update(deltaTime);
    }
}

// Attributes are provided by game via IAttributeSet; ASC does not own a fallback implementation.

bool AbilitySystemComponent::ApplyEffect(const GameplayEffect& effect)
{
    const auto& spec = effect.GetSpec();
    std::vector<GEAttributeModifier> mods;
    if (!effect.Evaluate(mOwnedTags, mods)) { return false; }

    IAttributeSet* attrs = GetAttributeSet();
    for (const auto& mod : mods)
    {
        if (!attrs) continue;
        const float current = attrs->Get(mod.Attr);
        float next = current;
        switch (mod.Op)
        {
        case GEAttributeOp::Add:      next = current + mod.Magnitude; break;
        case GEAttributeOp::Multiply: next = current * mod.Magnitude; break;
        case GEAttributeOp::Override: next = mod.Magnitude; break;
        }
        attrs->Set(mod.Attr, next);
    }

    if (spec.CooldownTag.IsValid() && spec.Cooldown > 0.0f)
    {
        mOwnedTags.AddTag(spec.CooldownTag);
        StartCooldown(spec.CooldownTag, spec.Cooldown);
    }
    return true;
}

void AbilitySystemComponent::StartCooldown(GameplayTag cooldownTag, float durationSec)
{
    mCooldownTimers[cooldownTag.GetId()] = durationSec;
}

void AbilitySystemComponent::UpdateCooldowns(float deltaTime)
{
    std::vector<uint32_t> toClear;
    for (auto& kv : mCooldownTimers)
    {
        kv.second -= deltaTime;
        if (kv.second <= 0.0f)
        {
            toClear.push_back(kv.first);
        }
    }
    for (auto id : toClear)
    {
        mCooldownTimers.erase(id);
        mOwnedTags.RemoveTag(GameplayTag(id));
    }
}

int AbilitySystemComponent::HandleGameplayEvent(const GameplayTag& eventTag, const GameplayEventData* payload)
{
    if (!eventTag.IsValid()) return 0;

    GameplayEventData data;
    if (payload) data = *payload;
    data.EventTag = eventTag;

    // 1. TriggerTags による Ability 発動
    int activated = 0;
    for (size_t i = 0; i < mSpecs.size(); ++i)
    {
        GameplayAbility* ability = EnsureInstance(mSpecs[i]);
        if (!ability || !ability->TriggerTags.HasTag(eventTag)) continue;
        if (InternalTryActivateAbility(mSpecs[i], &data)) ++activated;
    }

    // 2. Rx ストリームへ通知（購読者は GetGameplayEventStream / AddGameplayEventListener で受信）
    mEventSubject.get_subscriber().on_next(data);
    return activated;
}

int AbilitySystemComponent::HandleGameplayEvent(const std::string& tagPath, const GameplayEventData* payload)
{
    return HandleGameplayEvent(TagManager::Get().GetTag(tagPath), payload);
}

int AbilitySystemComponent::SendGameplayEventToActor(Actor* target, const std::string& tagPath, const GameplayEventData& payload)
{
    if (!target) return 0;
    auto* asc = target->GetComponent<AbilitySystemComponent>();
    if (!asc) return 0;
    return asc->HandleGameplayEvent(tagPath, &payload);
}

AbilitySystemComponent::~AbilitySystemComponent()
{
    // 購読者に完了を通知し、保持しているラムダ（キャプチャ）を解放させる
    mEventSubject.get_subscriber().on_completed();
}

rxcpp::composite_subscription AbilitySystemComponent::AddGameplayEventListener(const GameplayTag& eventTag, GameplayEventCallback callback)
{
    if (!eventTag.IsValid() || !callback) return rxcpp::composite_subscription();
    return GetGameplayEventStream(eventTag).subscribe(std::move(callback));
}

rxcpp::composite_subscription AbilitySystemComponent::AddGameplayEventListener(const std::string& tagPath, GameplayEventCallback callback)
{
    return AddGameplayEventListener(TagManager::Get().RegisterTag(tagPath), std::move(callback));
}
