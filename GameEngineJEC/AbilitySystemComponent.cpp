#include "AbilitySystemComponent.h"
#include <algorithm>
#include "TagManager.h"

/**
 * @file AbilitySystemComponent.cpp
 * @brief ASC 実装 (Dynamic Attributes + Effects + Cooldowns)
 */

GameplayAbilitySpecHandle AbilitySystemComponent::AddAbilitySpec(GameplayAbilitySpec::AbilityFactory factory, int level, GameplayTag inputTag)
{
    // Ability「クラス」（Factory）をSpecとして付与し、ハンドルを返す
    GameplayAbilitySpec spec;
    spec.Handle = GameplayAbilitySpecHandle{ ++mNextSpecId };
    spec.Factory = std::move(factory);
    spec.Level = level;
    spec.InputTag = inputTag;
    mSpecs.emplace_back(std::move(spec));
    return mSpecs.back().Handle;
}

void AbilitySystemComponent::RemoveAbilitySpec(GameplayAbilitySpecHandle handle)
{
    // ハンドル一致のSpecを削除
    mSpecs.erase(std::remove_if(mSpecs.begin(), mSpecs.end(), [&](const GameplayAbilitySpec& s){ return s.Handle == handle; }), mSpecs.end());
}

GameplayAbilitySpec* AbilitySystemComponent::FindSpecByInputTag(const GameplayTag& tag)
{
    // 入力タグ一致のSpecを検索
    for (auto& s : mSpecs) { if (s.InputTag == tag) return &s; }
    return nullptr;
}

bool AbilitySystemComponent::TryActivateAbilityByTag(const std::string& tagPath)
{
    // Abilityタグで発動（ActiveInstanceを生成してタグ一致なら起動）
    const GameplayTag tag = TagManager::Get().GetTag(tagPath);
    if (!tag.IsValid()) return false;

    for (auto& s : mSpecs)
    {
        if (!s.ActiveInstance && s.Factory)
        {
            s.ActiveInstance = s.Factory();
            if (!s.ActiveInstance) continue;
            if (!s.ActiveInstance->AbilityTags.HasTag(tag))
            {
                s.ActiveInstance.reset();
                continue;
            }
            if (s.ActiveInstance->CanActivate(mOwnedTags))
            {
                s.ActiveInstance->Activate();
                s.bActive = true;
                return true;
            }
            s.ActiveInstance.reset();
        }
    }
    return false;
}

bool AbilitySystemComponent::TryActivateAbilityByInputTag(const std::string& inputTagPath)
{
    // 入力タグで発動
    const GameplayTag tag = TagManager::Get().GetTag(inputTagPath);
    if (!tag.IsValid()) return false;
    if (auto* spec = FindSpecByInputTag(tag))
    {
        if (!spec->ActiveInstance && spec->Factory)
        {
            spec->ActiveInstance = spec->Factory();
        }
        if (spec->ActiveInstance && spec->ActiveInstance->CanActivate(mOwnedTags))
        {
            spec->ActiveInstance->Activate();
            spec->bActive = true;
            return true;
        }
        if (spec->ActiveInstance && !spec->bActive)
        {
            spec->ActiveInstance.reset();
        }
    }
    return false;
}

void AbilitySystemComponent::Update(float deltaTime)
{
    // 毎フレーム更新: クールダウン時間を減算し、発動中Abilityを更新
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

bool AbilitySystemComponent::ApplyEffect(const GameplayEffect& effect)
{
    // GE適用（属性変更 ＋ 必要ならクールダウン開始）
    const auto& spec = effect.GetSpec();
    bool ok = effect.ApplyInstant(mOwnedTags, mAttributes);
    if (ok && spec.CooldownTag.IsValid() && spec.Cooldown > 0.0f)
    {
        StartCooldown(spec.CooldownTag, spec.Cooldown);
    }
    return ok;
}

void AbilitySystemComponent::StartCooldown(GameplayTag cooldownTag, float durationSec)
{
    // クールダウンタグの残り秒を登録
    mCooldownTimers[cooldownTag.GetId()] = durationSec;
}

void AbilitySystemComponent::UpdateCooldowns(float deltaTime)
{
    // タイマー減算し、0以下になったタグを解除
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
