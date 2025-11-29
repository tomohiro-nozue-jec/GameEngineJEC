#pragma once
#include <memory>
#include <vector>
#include <unordered_map>
#include "TagContainer.h"
#include "Component.h"
#include "GameplayAbility.h"
#include "GameplayAbilitySpec.h"
#include "DynamicAttributeSet.h"
#include "GameplayEffect.h"

/**
 * @file AbilitySystemComponent.h
 * @brief Ability/Effect/Attributes を管理するASC (Dynamic Attribute対応)
 */
class AbilitySystemComponent : public Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有Actor
     * @param updateOrder 更新順（任意）
     */
    explicit AbilitySystemComponent(class Actor* owner, int updateOrder = 100) : Component(owner) {}
    explicit AbilitySystemComponent(class Actor* owner) : Component(owner) {}

    // --- Tags ---
    /** @brief 所持タグを付与する（TagManager で登録済みのパス推奨） */
    void GrantTag(const std::string& tagPath) { mOwnedTags.AddTag(tagPath); }
    /** @brief 所持タグを削除する */
    void RemoveTag(const GameplayTag& tag) { mOwnedTags.RemoveTag(tag); }
    /** @brief 所持タグコンテナを取得する */
    const TagContainer& GetOwnedTags() const { return mOwnedTags; }

    // --- Dynamic Attributes ---
    /** @brief 共有属性セットを取得する（MP/HP 等の管理用） */
    DynamicAttributeSet& GetAttributeSet() { return mAttributes; }
    const DynamicAttributeSet& GetAttributeSet() const { return mAttributes; }

    // --- Spec management ---
    /**
     * @brief Ability を Spec として付与する
     * @param factory Ability 生成用ファクトリ
     * @param level 能力レベル（将来拡張用）
     * @param inputTag 入力バインド用タグ
     * @return 付与した Spec のハンドル
     */
    GameplayAbilitySpecHandle AddAbilitySpec(GameplayAbilitySpec::AbilityFactory factory, int level = 1, GameplayTag inputTag = GameplayTag::Invalid());
    /** @brief 指定ハンドルの Spec を削除する */
    void RemoveAbilitySpec(GameplayAbilitySpecHandle handle);
    /** @brief 入力タグに一致する Spec を検索する */
    GameplayAbilitySpec* FindSpecByInputTag(const GameplayTag& tag);

    /**
     * @brief Ability を特定のクラスで生成して付与するテンプレート関数
     * @tparam T Ability クラス
     * @tparam Args 可変引数テンプレート（コンストラクタ引数）
     * @param level 能力レベル（将来拡張用）
     * @param inputTag 入力バインド用タグ
     * @param args コンストラクタ引数
     * @return 付与した Spec のハンドル
     */
    template <typename T, typename... Args>
    GameplayAbilitySpecHandle AddAbility(int level, GameplayTag inputTag, Args&&... args)
    {
        // コンストラクタ引数をタプルに保持してラムダ内で展開（発動時に生成）
        auto tupleArgs = std::make_tuple(std::forward<Args>(args)...);
        GameplayAbilitySpec::AbilityFactory factory =
            [tupleArgs]() mutable
            {
                return std::apply([](auto&&... unpack)
                {
                    return std::make_unique<T>(std::forward<decltype(unpack)>(unpack)...);
                }, tupleArgs);
            };
        return AddAbilitySpec(factory, level, inputTag);
    }

    // --- Activate ---
    /** @brief Abilityタグで発動を試みる */
    bool TryActivateAbilityByTag(const std::string& tagPath);
    /** @brief 入力タグで発動を試みる */
    bool TryActivateAbilityByInputTag(const std::string& inputTagPath);

    // --- Update ---
    /** @brief 毎フレーム更新（発動中Abilityの更新＋クールダウン更新） */
    void Update(float deltaTime) override;

    // --- GameplayEffect ---
    /** @brief GameplayEffect を適用する（属性変更・クールダウン開始） */
    bool ApplyEffect(const GameplayEffect& effect);
    /** @brief クールダウンを開始する（内部タイマーに登録） */
    void StartCooldown(GameplayTag cooldownTag, float durationSec);
    /** @brief クールダウンの残時間を更新し、完了時にタグ解除する */
    void UpdateCooldowns(float deltaTime);

private:
    TagContainer mOwnedTags;                         /**< アクターの所持タグ */
    std::vector<GameplayAbilitySpec> mSpecs;         /**< 所持 Ability の Spec 一覧 */
    uint32_t mNextSpecId{0};                         /**< Spec ハンドル採番 */

    DynamicAttributeSet mAttributes;                 /**< 共有属性（MP/HP 等） */
    std::unordered_map<uint32_t, float> mCooldownTimers; /**< クールダウン: CooldownTag.Id → 残り秒 */
};
