#pragma once
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include "TagContainer.h"
#include "Component.h"
#include "GameplayAbility.h"
#include "GameplayAbilitySpec.h"
#include "GameplayEventData.h"
#include "IAttributeSet.h"
#include "GameplayEffect.h"
#include "rx.hpp"

/**
 * @file AbilitySystemComponent.h
 * @brief Ability/Effect/Attributes を管理するASC
 */

// DynamicAttributeSet used for engine-level attribute access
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
    // UE5寄せ: ゲーム固有の固定フィールドAttributeSet
    IAttributeSet* GetAttributeSet() { return mExternalAttributes; }
    const IAttributeSet* GetAttributeSet() const { return mExternalAttributes; }
    void SetExternalAttributeSet(IAttributeSet* attrs) { mExternalAttributes = attrs; }

    // --- Spec management ---
    /**
     * @brief Ability を Spec として付与する
     * @param factory Ability 生成用ファクトリ
     * @param level 能力レベル（将来拡張用）
     * @param inputTag 入力バインド用タグ（UE5準拠ではID推奨。ここでは保持のみ）
     * @return 付与した Spec のハンドル
     */
    GameplayAbilitySpecHandle AddAbilitySpec(GameplayAbilitySpec::AbilityFactory factory, int level = 1, GameplayTag inputTag = GameplayTag::Invalid());
    /** @brief 指定ハンドルの Spec を削除する */
    void RemoveAbilitySpec(GameplayAbilitySpecHandle handle);

    // 簡易テンプレート: Ability型と引数で登録（既存コード互換維持）
    template <typename T, typename... Args>
    GameplayAbilitySpecHandle AddAbility(int level, GameplayTag inputTag, Args&&... args)
    {
        auto tupleArgs = std::make_tuple(std::forward<Args>(args)...);
        GameplayAbilitySpec::AbilityFactory factory = [tupleArgs]() mutable {
            return std::apply([](auto&&... unpack) {
                return std::make_unique<T>(std::forward<decltype(unpack)>(unpack)...);
            }, tupleArgs);
        };
        return AddAbilitySpec(factory, level, inputTag);
    }

    // --- Activate ---
    /** @brief Abilityタグで発動を試みる（UE5: TryActivateAbilitiesByTag 相当） */
    bool TryActivateAbilityByTag(const std::string& tagPath);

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

    // --- GameplayEvent ---
    using GameplayEventCallback = std::function<void(const GameplayEventData&)>;

    ~AbilitySystemComponent() override;

    /** @brief 指定タグのイベントストリームを取得する（購読側で Rx 演算子を合成可能） */
    rxcpp::observable<GameplayEventData> GetGameplayEventStream(const GameplayTag& eventTag) const
    {
        return mEventSubject.get_observable()
            .filter([id = eventTag.GetId()](const GameplayEventData& e) { return e.EventTag.GetId() == id; });
    }

    /**
     * @brief イベントの購読（GetGameplayEventStream の簡易版）
     * @return 解除用サブスクリプション（unsubscribe() で解除）
     */
    rxcpp::composite_subscription AddGameplayEventListener(const GameplayTag& eventTag, GameplayEventCallback callback);
    rxcpp::composite_subscription AddGameplayEventListener(const std::string& tagPath, GameplayEventCallback callback);

    /**
     * @brief GameplayEvent を処理する（UE5: HandleGameplayEvent 相当）
     * 1. TriggerTags に一致する Ability を発動
     * 2. Rx ストリームの購読者へ通知
     * @return 発動した Ability の数
     */
    int HandleGameplayEvent(const GameplayTag& eventTag, const GameplayEventData* payload = nullptr);
    int HandleGameplayEvent(const std::string& tagPath, const GameplayEventData* payload = nullptr);

    /**
     * @brief 対象アクターの ASC にイベントを送る（UE5: SendGameplayEventToActor 相当）
     * @return 発動した Ability の数
     */
    static int SendGameplayEventToActor(class Actor* target, const std::string& tagPath, const GameplayEventData& payload = {});

    /** @brief Ability インスタンスを（未生成なら）生成し、ASC 参照を設定する */
    GameplayAbility* EnsureInstance(GameplayAbilitySpec& spec);
    /** @brief 発動を試みる（CanActivateAbility → ActivateAbility） */
    bool InternalTryActivateAbility(GameplayAbilitySpec& spec, const GameplayEventData* eventData);

private:
    TagContainer mOwnedTags;                         /**< アクターの所持タグ */
    std::vector<GameplayAbilitySpec> mSpecs;         /**< 所持 Ability の Spec 一覧 */
    uint32_t mNextSpecId{0};                         /**< Spec ハンドル採番 */

    std::unordered_map<uint32_t, float> mCooldownTimers; /**< クールダウン: CooldownTag.Id → 残り秒 */
    IAttributeSet* mExternalAttributes{ nullptr }; /**< 外部所有の属性セット参照 */

    rxcpp::subjects::subject<GameplayEventData> mEventSubject; /**< 全イベントの流れ */
};
