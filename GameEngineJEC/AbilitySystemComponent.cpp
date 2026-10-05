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
    // Ability「クラス」（Factory）をSpecとして付与し、ハンドルを返す
    GameplayAbilitySpec spec;
    spec.Handle = GameplayAbilitySpecHandle{ ++mNextSpecId };
    spec.Factory = std::move(factory);
    spec.Level = level;
    spec.InputTag = inputTag; // 保持のみ（UE5ではInputIDが推奨）
    // 登録時に生成（コンストラクタ呼出し）
    if (spec.Factory)
    {
        spec.ActiveInstance = spec.Factory();
        spec.bActive = false;
    }
    mSpecs.emplace_back(std::move(spec));
    return mSpecs.back().Handle;
}

void AbilitySystemComponent::RemoveAbilitySpec(GameplayAbilitySpecHandle handle)
{
    mSpecs.erase(std::remove_if(mSpecs.begin(), mSpecs.end(), [&](const GameplayAbilitySpec& s){ return s.Handle == handle; }), mSpecs.end());
}

bool AbilitySystemComponent::TryActivateAbilityByTag(const std::string& tagPath)
{
    // Abilityタグで発動（UE5: TryActivateAbilitiesByTag 相当）
    const GameplayTag tag = TagManager::Get().GetTag(tagPath);
    if (!tag.IsValid()) return false;

    for (auto& s : mSpecs)
    {
        if (!s.ActiveInstance && s.Factory)
        {
            s.ActiveInstance = s.Factory();
        }
        if (!s.ActiveInstance) continue;
        if (!s.ActiveInstance->AbilityTags.HasTag(tag)) continue;
        if (s.ActiveInstance->CanActivate(mOwnedTags))
        {
            s.ActiveInstance->Activate();
            s.bActive = true;
            return true;
        }
    }
    return false;
}

void AbilitySystemComponent::Update(float deltaTime)
{
    Component::Update(deltaTime);
    UpdateCooldowns(deltaTime);
    for (auto& spec : mSpecs)
    {
        if (spec.bActive && spec.ActiveInstance)
        {
            spec.ActiveInstance->Update(deltaTime);
        }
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
    for (size_t i = 0; i < mSpecs.size(); ++i) // 発動中に Spec が増えても安全なようにインデックスで回す
    {
        auto& s = mSpecs[i];
        if (!s.ActiveInstance && s.Factory)
        {
            s.ActiveInstance = s.Factory();
        }
        if (!s.ActiveInstance) continue;
        if (!s.ActiveInstance->TriggerTags.HasTag(eventTag)) continue;
        if (!s.ActiveInstance->CanActivate(mOwnedTags)) continue;

        s.ActiveInstance->ActivateFromEvent(data);
        s.bActive = true;
        ++activated;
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
