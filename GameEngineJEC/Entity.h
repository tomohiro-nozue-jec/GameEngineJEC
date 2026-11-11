// ----------------------------------------------------------------
// GameEngineJEC - ECS Hybrid Execution Infrastructure
// Entity: 軽量なハンドル型（Index + Generation）
// ----------------------------------------------------------------

#pragma once
#include <cstdint>

/**
 * @file Entity.h
 * @brief ECSハイブリッド実行基盤におけるEntityハンドルの定義
 */

 /**
  * @brief Entityを識別するための軽量ハンドル
  *
  * Index（配列上の位置）とGeneration（再利用検出用の世代番号）を持つ。
  * Indexが再利用されてもGenerationが異なれば「古いEntity」として無効判定できる。
  */
struct Entity
{
    /// 配列上のインデックス
    uint32_t Index{ 0 };
    /// 世代番号（再利用のたびにインクリメントされる）
    uint32_t Generation{ 0 };

    /**
     * @brief 無効なEntityを表す定数を取得
     * @return 無効なEntity
     */
    static const Entity& Invalid()
    {
        static const Entity invalid{ 0, 0 };
        return invalid;
    }

    /**
     * @brief Index==0かつGeneration==0かどうかで簡易無効判定
     * @note 真の有効性判定は EntityRegistry::IsValid() を使用すること
     */
    [[nodiscard]] bool IsNull() const { return Index == 0 && Generation == 0; }

    /// 等価比較
    bool operator==(const Entity& rhs) const
    {
        return Index == rhs.Index && Generation == rhs.Generation;
    }

    /// 非等価比較
    bool operator!=(const Entity& rhs) const
    {
        return !(*this == rhs);
    }
};

/**
 * @brief std::unordered_map等で使用するためのハッシュ関数オブジェクト
 */
struct EntityHash
{
    size_t operator()(const Entity& e) const
    {
        // Index(上位32bit) と Generation(下位32bit) を合成
        return (static_cast<size_t>(e.Index) << 32) ^ static_cast<size_t>(e.Generation);
    }
};