#include "AbilitySystemComponent.h"
#include <algorithm>
#include "TagManager.h"

/**
 * @file AbilitySystemComponent.cpp
 * @brief AbilitySystemComponent の実装（Factory＋ActiveInstance 方式）
 */

GameplayAbilitySpecHandle AbilitySystemComponent::AddAbilitySpec(GameplayAbilitySpec::AbilityFactory factory, int level, GameplayTag inputTag)
{
    // Ability「クラス」（工場）をSpecとして付与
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

GameplayAbilitySpec* AbilitySystemComponent::FindSpecByAbilityTag(const GameplayTag& tag)
{
    // ActiveInstance の AbilityTags で検索（最小仕様）
    for (auto& s : mSpecs)
    {
        if (s.ActiveInstance && s.ActiveInstance->AbilityTags.HasTag(tag))
        {
            return &s;
        }
    }
    return nullptr;
}

bool AbilitySystemComponent::TryActivateAbilityByTag(const std::string& tagPath)
{
    // Abilityタグで発動
    const GameplayTag tag = TagManager::Get().GetTag(tagPath);
    if (!tag.IsValid()) return false;

    // 既にActiveなSpecから検索（再発動/再起動が必要ならここで扱う）
    if (auto* spec = FindSpecByAbilityTag(tag))
    {
        if (spec->ActiveInstance && spec->ActiveInstance->CanActivate(mOwnedTags))
        {
            spec->ActiveInstance->Activate();
            spec->bActive = true;
            return true;
        }
    }

    // 未アクティブならFactoryから生成して起動
    for (auto& s : mSpecs)
    {
        if (!s.ActiveInstance && s.Factory)
        {
            s.ActiveInstance = s.Factory();
            if (!s.ActiveInstance) continue;
            if (!s.ActiveInstance->AbilityTags.HasTag(tag))
            {
                // タグが合わなければ破棄
                s.ActiveInstance.reset();
                continue;
            }
            if (s.ActiveInstance->CanActivate(mOwnedTags))
            {
                s.ActiveInstance->Activate();
                s.bActive = true;
                return true;
            }
            // 失敗ならインスタンスを破棄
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
        // 失敗時は破棄
        if (spec->ActiveInstance && !spec->bActive)
        {
            spec->ActiveInstance.reset();
        }
    }
    return false;
}

void AbilitySystemComponent::Update(float deltaTime)
{
    // 発動中のAbilityのみTick
    Component::Update(deltaTime);
    for (auto& spec : mSpecs)
    {
        if (spec.bActive && spec.ActiveInstance)
        {
            spec.ActiveInstance->Update(deltaTime);
        }
    }
}
