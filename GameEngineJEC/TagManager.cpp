#include "TagManager.h"

/**
 * @file TagManager.cpp
 * @brief GameplayTag/TagManager の実装
 */

TagManager& TagManager::Get()
{
    // スレッドセーフな関数スコープstatic
    static TagManager instance;
    return instance;
}

GameplayTag TagManager::RegisterTag(const std::string& tagPath)
{
    std::lock_guard<std::mutex> lock(mMutex);
    // 既存チェック
    auto it = mStringToId.find(tagPath);
    if (it != mStringToId.end())
    {
        return GameplayTag(it->second);
    }
    // 新規発行（0は無効のため1始まり）
    const uint32_t id = mNextId++;
    mStringToId.emplace(tagPath, id);
    mIdToString.emplace(id, tagPath);
    return GameplayTag(id);
}

GameplayTag TagManager::GetTag(const std::string& tagPath) const
{
    std::lock_guard<std::mutex> lock(mMutex);
    auto it = mStringToId.find(tagPath);
    if (it != mStringToId.end())
    {
        return GameplayTag(it->second);
    }
    return GameplayTag::Invalid();
}

std::string TagManager::GetTagPath(GameplayTag tag) const
{
    std::lock_guard<std::mutex> lock(mMutex);
    auto it = mIdToString.find(tag.GetId());
    if (it != mIdToString.end())
    {
        return it->second;
    }
    return std::string();
}
