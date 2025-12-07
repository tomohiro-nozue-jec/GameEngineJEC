#pragma once
#include <string>
#include <unordered_map>
#include <mutex>
#include <cstdint>

/**
 * @file TagManager.h
 * @brief 文字列タグをIDに変換・管理する最小のGameplayTagシステム
 */

/**
 * @brief タグを表す軽量IDクラス（0は無効）
 */
class GameplayTag
{
public:
    GameplayTag() = default;
    explicit GameplayTag(uint32_t id) : mId(id) {}
    /** @brief 無効タグを取得 */
    static GameplayTag Invalid() { return GameplayTag(0); }
    /** @brief 内部IDを取得 */
    [[nodiscard]] uint32_t GetId() const { return mId; }
    /** @brief 有効なタグか */
    [[nodiscard]] bool IsValid() const { return mId != 0; }
    bool operator==(const GameplayTag& rhs) const { return mId == rhs.mId; }
    bool operator!=(const GameplayTag& rhs) const { return mId != rhs.mId; }
    struct Hash { size_t operator()(const GameplayTag& t) const { return std::hash<uint32_t>()(t.GetId()); } };
private:
    uint32_t mId{0};
};

/**
 * @brief タグ名とIDの相互変換・登録を行うマネージャ
 */
class TagManager
{
public:
    /** @brief シングルトン取得 */
    static TagManager& Get();

    /**
     * @brief タグパスを登録（既存なら既存IDを返す）
     * @param tagPath 例: "Ability.Jump"
     */
    GameplayTag RegisterTag(const std::string& tagPath);
    /**
     * @brief 既存のタグパスからID取得（未登録なら無効）
     */
    GameplayTag GetTag(const std::string& tagPath) const;
    /**
     * @brief IDからタグパスを取得（未登録なら空文字）
     */
    std::string GetTagPath(GameplayTag tag) const;

private:
    TagManager() = default;
    TagManager(const TagManager&) = delete;
    TagManager& operator=(const TagManager&) = delete;

    mutable std::mutex mMutex;                        /**< スレッドセーフ用ミューテックス */
    std::unordered_map<std::string, uint32_t> mStringToId; /**< 文字列→ID */
    std::unordered_map<uint32_t, std::string> mIdToString; /**< ID→文字列 */
    uint32_t mNextId{1}; // 0 reserved for invalid
};
