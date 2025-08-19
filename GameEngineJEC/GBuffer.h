// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <vector>

/**
 * @brief Gバッファ管理クラス
 */
class GBuffer
{
public:
    /**
     * @brief Gバッファに格納するデータ種別
     */
    enum Type
    {
        /**
         * @brief ディフューズ（アルベド）テクスチャ
         */
        EDiffuse = 0,
        /**
         * @brief 法線テクスチャ
         */
        ENormal,
        /**
         * @brief ワールド座標テクスチャ
         */
        EWorldPos,
        /**
         * @brief Gバッファテクスチャ数
         */
        NUM_GBUFFER_TEXTURES
    };

    /**
     * @brief コンストラクタ
     */
    GBuffer();

    /**
     * @brief デストラクタ
     */
    ~GBuffer();

    /**
     * @brief Gバッファの作成
     * @param width 幅
     * @param height 高さ
     * @return 成功時true
     */
    bool Create(int width, int height);

    /**
     * @brief Gバッファの破棄
     */
    void Destroy();

    /**
     * @brief 指定種別のテクスチャ取得
     * @param type テクスチャ種別
     * @return テクスチャポインタ
     */
    class Texture* GetTexture(Type type);

    /**
     * @brief フレームバッファオブジェクトID取得
     * @return FBO ID
     */
    unsigned int GetBufferID() const { return mBufferID; }

    /**
     * @brief 全Gバッファテクスチャをサンプリング用にアクティブ化
     */
    void SetTexturesActive();

private:
    /**
     * @brief Gバッファに関連付けられたテクスチャ配列
     */
    std::vector<class Texture*> mTextures;

    /**
     * @brief フレームバッファオブジェクトID
     */
    unsigned int mBufferID;
};
