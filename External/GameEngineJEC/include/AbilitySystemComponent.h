#pragma once
#include <memory>
#include <vector>
#include "TagContainer.h"
#include "Component.h"
#include "GameplayAbility.h"
#include "GameplayAbilitySpec.h"

/**
 * @file AbilitySystemComponent.h
 * @brief Abilityの管理・発動・更新を行う最小ASC
 */
class AbilitySystemComponent : public Component
{
public:
    explicit AbilitySystemComponent(class Actor* owner, int updateOrder = 100) : Component(owner) {}

    /** @brief 所持タグを付与 */
    void GrantTag(const std::string& tagPath) { mOwnedTags.AddTag(tagPath); }
    /** @brief 所持タグを削除 */
    void RemoveTag(const GameplayTag& tag) { mOwnedTags.RemoveTag(tag); }
    /** @brief 所持タグコンテナ取得 */
    const TagContainer& GetOwnedTags() const { return mOwnedTags; }

    // --- Spec management ---
    GameplayAbilitySpecHandle AddAbilitySpec(GameplayAbilitySpec::AbilityFactory factory, int level = 1, GameplayTag inputTag = GameplayTag::Invalid());
    void RemoveAbilitySpec(GameplayAbilitySpecHandle handle);

    GameplayAbilitySpec* FindSpecByInputTag(const GameplayTag& tag);
    GameplayAbilitySpec* FindSpecByAbilityTag(const GameplayTag& tag);

    // --- Activate ---
    bool TryActivateAbilityByTag(const std::string& tagPath);
    bool TryActivateAbilityByInputTag(const std::string& inputTagPath);

    /** @brief 発動中のAbilityのみ更新 */
    void Update(float deltaTime) override;

private:
    TagContainer mOwnedTags;                 /**< アクターの所持タグ */
    std::vector<GameplayAbilitySpec> mSpecs; /**< 所持AbilityのSpec一覧 */
    uint32_t mNextSpecId{0};                 /**< Specハンドル採番 */
};
