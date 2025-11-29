#pragma once
#include <cstdint>
#include <memory>
#include <functional>
#include "TagManager.h"
#include "GameplayAbility.h"
#include "TagContainer.h"

/**
 * @file GameplayAbilitySpec.h
 * @brief Abilityの付与単位（UEのFGameplayAbilitySpec相当の簡易版）
 */
struct GameplayAbilitySpecHandle
{
    uint32_t Id{0};                         /**< 識別用ハンドル */
    bool IsValid() const { return Id != 0; } /**< 有効判定 */
    bool operator==(const GameplayAbilitySpecHandle& rhs) const { return Id == rhs.Id; }
};

/**
 * @brief Abilityとその状態をまとめたSpec
 */
struct GameplayAbilitySpec
{
    using AbilityFactory = std::function<std::unique_ptr<GameplayAbility>()>; /**< Ability生成用ファクトリ */

    GameplayAbilitySpecHandle Handle{};             /**< Specハンドル */
    AbilityFactory Factory{};                        /**< Abilityクラス（ファクトリ） */
    std::unique_ptr<GameplayAbility> ActiveInstance; /**< 起動中インスタンス */
    int Level{1};                                   /**< 能力レベル（将来拡張用） */
    bool bActive{false};                            /**< 発動中フラグ */
    TagContainer DynamicTags{};                     /**< 実行時に付与される動的タグ */
    GameplayTag InputTag{ GameplayTag::Invalid() }; /**< 入力バインド用タグ */
};
