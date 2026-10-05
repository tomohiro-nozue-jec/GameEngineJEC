#pragma once
#include "TagManager.h"

/**
 * @file GameplayEventData.h
 * @brief GameplayEvent で送るペイロード（UEのFGameplayEventData簡易版）
 */
struct GameplayEventData
{
    GameplayTag EventTag{ GameplayTag::Invalid() }; /**< イベントタグ */
    class Actor* Instigator{ nullptr };             /**< 発生元 */
    class Actor* Target{ nullptr };                 /**< 対象 */
    void* OptionalObject{ nullptr };                /**< 任意の追加データ */
    float EventMagnitude{ 0.0f };                   /**< 数値パラメータ */
};