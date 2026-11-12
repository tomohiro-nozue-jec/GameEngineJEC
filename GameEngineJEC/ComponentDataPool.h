// ----------------------------------------------------------------
// GameEngineJEC - ECS Hybrid Execution Infrastructure
// ComponentDataPool: Entity::IndexをキーにComponentDataを配列管理する汎用プール
// ----------------------------------------------------------------

#pragma once
#include <vector>
#include <cstdint>
#include "Entity.h"

/**
 * @file ComponentDataPool.h
 * @brief ComponentDataをSoA(Structure of Arrays)形式で管理する汎用プール
 *
 * Entity::Indexをキーとして、TransformData/VelocityData/LifetimeDataなどの
 * ComponentDataを密な配列として保持する。System側はGetDense()で
 * 配列を直接走査することで、キャッシュ効率の良い一括処理が行える。
 *
 * @tparam TData 保持するComponentData型（TransformData等）
 */
template <typename TData>
class ComponentDataPool
{
public:
    ComponentDataPool() = default;

    /**
     * @brief 指定Entityにデータを割り当てる（未割り当てなら新規追加、割り当て済みなら上書き）
     * @param entity 対象Entity
     * @param data 割り当てるデータ
     */
    void Assign(const Entity& entity, const TData& data = TData{})
    {
        EnsureSparseCapacity(entity.Index);

        int32_t denseIndex = mSparse[entity.Index];
        if (denseIndex >= 0)
        {
            // 既に割り当て済みなら上書き
            mDense[denseIndex] = data;
            return;
        }

        mSparse[entity.Index] = static_cast<int32_t>(mDense.size());
        mDenseToEntity.emplace_back(entity);
        mDense.emplace_back(data);
    }

    /**
     * @brief 指定Entityのデータ割り当てを解除する
     * @param entity 対象Entity
     * @return 解除に成功したか（元々未割り当てならfalse）
     */
    bool Remove(const Entity& entity)
    {
        if (!Has(entity))
        {
            return false;
        }

        int32_t removeIndex = mSparse[entity.Index];
        int32_t lastIndex = static_cast<int32_t>(mDense.size()) - 1;

        // 末尾要素を削除位置へスワップしてpop_back（O(1)削除）
        if (removeIndex != lastIndex)
        {
            mDense[removeIndex] = mDense[lastIndex];
            mDenseToEntity[removeIndex] = mDenseToEntity[lastIndex];
            mSparse[mDenseToEntity[removeIndex].Index] = removeIndex;
        }

        mDense.pop_back();
        mDenseToEntity.pop_back();
        mSparse[entity.Index] = -1;
        return true;
    }

    /**
     * @brief 指定Entityがデータを持っているか
     * @param entity 対象Entity
     * @return 持っていればtrue
     */
    [[nodiscard]] bool Has(const Entity& entity) const
    {
        if (entity.Index >= mSparse.size())
        {
            return false;
        }
        return mSparse[entity.Index] >= 0;
    }

    /**
     * @brief 指定Entityのデータを取得する（存在前提、呼び出し前にHas()で確認すること）
     * @param entity 対象Entity
     * @return データへの参照
     */
    [[nodiscard]] TData& Get(const Entity& entity)
    {
        return mDense[mSparse[entity.Index]];
    }

    /// @overload
    [[nodiscard]] const TData& Get(const Entity& entity) const
    {
        return mDense[mSparse[entity.Index]];
    }

    /**
     * @brief 密な配列（データ本体）を取得する。System側の一括走査用
     * @return TDataの密な配列
     */
    [[nodiscard]] std::vector<TData>& GetDense() { return mDense; }

    /// @overload
    [[nodiscard]] const std::vector<TData>& GetDense() const { return mDense; }

    /**
     * @brief 密な配列のインデックスに対応するEntityを取得する
     * @return Entityの密な配列（GetDense()と同じ順序）
     */
    [[nodiscard]] const std::vector<Entity>& GetDenseEntities() const { return mDenseToEntity; }

    /**
     * @brief 保持しているデータ数を取得する
     * @return データ数
     */
    [[nodiscard]] size_t Size() const { return mDense.size(); }

    /**
     * @brief 全データをクリアする
     */
    void Clear()
    {
        mDense.clear();
        mDenseToEntity.clear();
        mSparse.clear();
    }

private:
    /**
     * @brief SparseインデックスがEntity::Indexに追従できるよう、必要分だけ拡張する
     * @param index 必要なインデックス
     */
    void EnsureSparseCapacity(uint32_t index)
    {
        if (index >= mSparse.size())
        {
            mSparse.resize(index + 1, -1);
        }
    }

    /// Entity::Index -> Dense配列上のインデックス（未割り当ては-1）
    std::vector<int32_t> mSparse;
    /// 密な配列として保持される実データ
    std::vector<TData> mDense;
    /// mDenseと同じ順序で対応するEntity（削除時の逆引きに使用）
    std::vector<Entity> mDenseToEntity;
};