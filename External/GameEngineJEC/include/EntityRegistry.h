// ----------------------------------------------------------------
// GameEngineJEC - ECS Hybrid Execution Infrastructure
// EntityRegistry: Entityの生成・破棄・有効性管理
// ----------------------------------------------------------------

#pragma once
#include <vector>
#include <cstdint>
#include "Entity.h"

/**
 * @file EntityRegistry.h
 * @brief Entityの採番・破棄・有効性チェックを行うレジストリ
 */

 /**
  * @brief Entityのライフサイクルを管理するクラス
  *
  * - Create(): 新規Entityを発行する（フリーリストがあれば再利用）
  * - Destroy(): Entityを破棄し、Indexをフリーリストへ戻す（Generationをインクリメント）
  * - IsValid(): 指定Entityが現在も有効かどうかを判定する
  *
  * Index配列の再利用時にGenerationを進めることで、
  * 破棄済みEntityへの古い参照を安全に検出できる。
  */
class EntityRegistry
{
public:
    EntityRegistry() = default;
    ~EntityRegistry() = default;

    /**
     * @brief 新規Entityを生成する
     * @return 生成したEntity
     */
    Entity Create()
    {
        uint32_t index;
        if (!mFreeIndices.empty())
        {
            index = mFreeIndices.back();
            mFreeIndices.pop_back();
        }
        else
        {
            index = static_cast<uint32_t>(mGenerations.size());
            mGenerations.emplace_back(0);
            mAlive.emplace_back(false);
        }

        mAlive[index] = true;
        return Entity{ index, mGenerations[index] };
    }

    /**
     * @brief Entityを破棄する
     * @param entity 破棄対象のEntity
     * @return 破棄に成功したか（既に無効な場合はfalse）
     */
    bool Destroy(const Entity& entity)
    {
        if (!IsValid(entity))
        {
            return false;
        }

        mAlive[entity.Index] = false;
        ++mGenerations[entity.Index];
        mFreeIndices.emplace_back(entity.Index);
        return true;
    }

    /**
     * @brief Entityが現在も有効かどうかを判定する
     * @param entity 判定対象のEntity
     * @return 有効であればtrue
     */
    [[nodiscard]] bool IsValid(const Entity& entity) const
    {
        if (entity.Index >= mGenerations.size())
        {
            return false;
        }
        return mAlive[entity.Index] && mGenerations[entity.Index] == entity.Generation;
    }

    /**
     * @brief 現在生存しているEntityの数を取得する
     * @return 生存Entity数
     */
    [[nodiscard]] size_t GetAliveCount() const
    {
        size_t count = 0;
        for (bool alive : mAlive)
        {
            if (alive) { ++count; }
        }
        return count;
    }

    /**
     * @brief 発行済み（生存・破棄済み含む）Indexの総数を取得する
     * @return 発行済みIndex数
     */
    [[nodiscard]] size_t GetCapacity() const
    {
        return mGenerations.size();
    }

    /**
     * @brief 全Entityを破棄し、レジストリをクリアする
     */
    void Clear()
    {
        mGenerations.clear();
        mAlive.clear();
        mFreeIndices.clear();
    }

private:
    /// Index毎の世代番号
    std::vector<uint32_t> mGenerations;
    /// Index毎の生存フラグ
    std::vector<bool> mAlive;
    /// 再利用可能なIndexのフリーリスト
    std::vector<uint32_t> mFreeIndices;
};