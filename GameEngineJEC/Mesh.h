// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <vector>
#include <string>
#include "JecMath.h"

/**
 * @brief AABB（軸平行境界ボックス）構造体
 */
struct AABB
{
    /**
     * @brief コンストラクタ
     * @param min 最小座標
     * @param max 最大座標
     */
    AABB(const Vector3& min, const Vector3& max);

    /**
     * @brief 指定点を考慮してAABBを拡張
     * @param point 対象点
     */
    void UpdateMinMax(const Vector3& point);

    /// 最小座標
    Vector3 mMin;
    /// 最大座標
    Vector3 mMax;
};

/**
 * @brief メッシュデータ管理クラス
 */
class Mesh
{
public:
    Mesh();
    ~Mesh();

    /**
     * @brief メッシュのロード
     * @param fileName ファイル名
     * @param renderer レンダラー
     * @return 成功時true
     */
    bool Load(const std::string& fileName, class Renderer* renderer);

    /**
     * @brief メッシュのアンロード
     */
    void Unload();

    /**
     * @brief 頂点配列の取得
     */
    class VertexArray* GetVertexArray() { return mVertexArray; }

    /**
     * @brief 指定インデックスのテクスチャ取得
     */
    class Texture* GetTexture(size_t index);

    /**
     * @brief シェーダ名取得
     */
    const std::string& GetShaderName() const { return mShaderName; }

    /**
     * @brief オブジェクト空間での半径取得
     */
    float GetRadius() const { return mRadius; }

    /**
     * @brief オブジェクト空間でのAABB取得
     */
    const AABB& GetBox() const { return mBox; }

    /**
     * @brief スペキュラパワー取得
     */
    float GetSpecPower() const { return mSpecPower; }

private:
    /// AABB
    AABB mBox;
    /// テクスチャ配列
    std::vector<class Texture*> mTextures{};
    /// 頂点配列
    class VertexArray* mVertexArray{nullptr};
    /// シェーダ名
    std::string mShaderName{};
    /// 半径
    float mRadius{0.0f};
    /// スペキュラパワー
    float mSpecPower{0.0f};
};
