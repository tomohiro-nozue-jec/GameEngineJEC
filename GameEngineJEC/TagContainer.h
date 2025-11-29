#pragma once
#include <unordered_set>
#include "TagManager.h"

/**
 * @file TagContainer.h
 * @brief 複数のGameplayTagを保持し、各種判定を行うコンテナ
 */
class TagContainer
{
public:
    /** @brief タグ追加（無効タグは無視） */
    void AddTag(const GameplayTag& tag) { if (tag.IsValid()) mTags.insert(tag); }
    /** @brief タグパスから追加（未登録なら登録してから追加） */
    void AddTag(const std::string& tagPath) { AddTag(TagManager::Get().RegisterTag(tagPath)); }
    /** @brief タグ削除 */
    void RemoveTag(const GameplayTag& tag) { mTags.erase(tag); }
    /** @brief タグを保持しているか */
    bool HasTag(const GameplayTag& tag) const { return mTags.find(tag) != mTags.end(); }
    /** @brief 引数のいずれかのタグを保持しているか */
    bool HasAny(const TagContainer& other) const {
        for (const auto& t : other.mTags) { if (HasTag(t)) return true; }
        return false;
    }
    /** @brief 引数の全てのタグを保持しているか */
    bool HasAll(const TagContainer& other) const {
        for (const auto& t : other.mTags) { if (!HasTag(t)) return false; }
        return true;
    }
    /** @brief 内部集合を取得 */
    const std::unordered_set<GameplayTag, GameplayTag::Hash>& GetTags() const { return mTags; }
private:
    std::unordered_set<GameplayTag, GameplayTag::Hash> mTags; /**< タグ集合 */
};
