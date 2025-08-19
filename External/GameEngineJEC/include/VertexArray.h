// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

/**
 * @brief 頂点配列管理クラス
 */
class VertexArray
{
public:
    /**
     * @brief 頂点レイアウト種別
     */
    enum Layout
    {
        PosNormTex,      ///< 位置・法線・テクスチャ
        PosNormSkinTex   ///< 位置・法線・スキン・テクスチャ
    };

    /**
     * @brief コンストラクタ
     * @param verts 頂点データ
     * @param numVerts 頂点数
     * @param layout レイアウト
     * @param indices インデックスデータ
     * @param numIndices インデックス数
     */
    VertexArray(const void* verts, unsigned int numVerts, Layout layout,
        const unsigned int* indices, unsigned int numIndices);

    /**
     * @brief デストラクタ
     */
    ~VertexArray();

    /**
     * @brief この頂点配列をアクティブにする
     */
    void SetActive();

    /**
     * @brief インデックス数取得
     * @return インデックス数
     */
    unsigned int GetNumIndices() const { return mNumIndices; }

    /**
     * @brief 頂点数取得
     * @return 頂点数
     */
    unsigned int GetNumVerts() const { return mNumVerts; }

private:
    /**
     * @brief 頂点数
     */
    unsigned int mNumVerts{0};
    /**
     * @brief インデックス数
     */
    unsigned int mNumIndices{0};
    /**
     * @brief 頂点バッファID
     */
    unsigned int mVertexBuffer{0};
    /**
     * @brief インデックスバッファID
     */
    unsigned int mIndexBuffer{0};
    /**
     * @brief VAO ID
     */
    unsigned int mVertexArray{0};
};
