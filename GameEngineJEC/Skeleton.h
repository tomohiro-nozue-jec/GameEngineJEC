// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "BoneTransform.h"
#include <string>
#include <vector>

/**
 * @brief スケルトン（ボーン階層）管理クラス
 */
class Skeleton
{
public:
    /**
     * @brief ボーン情報構造体
     */
    struct Bone
    {
        /**
         * @brief ボーンのローカルバインドポーズ
         */
        BoneTransform mLocalBindPose{};
        /**
         * @brief ボーン名
         */
        std::string mName{};
        /**
         * @brief 親ボーンインデックス（-1でルート）
         */
        int mParent{-1};
    };

    /**
     * @brief ファイルからスケルトンをロード
     * @param fileName ファイル名
     * @return 成功時true
     */
    bool Load(const std::string& fileName);

    /**
     * @brief ボーン数取得
     * @return ボーン数
     */
    size_t GetNumBones() const { return mBones.size(); }

    /**
     * @brief 指定インデックスのボーン取得
     * @param idx インデックス
     * @return ボーン
     */
    const Bone& GetBone(size_t idx) const { return mBones[idx]; }

    /**
     * @brief 全ボーン配列取得
     * @return ボーン配列
     */
    const std::vector<Bone>& GetBones() const { return mBones; }

    /**
     * @brief 各ボーンのグローバル逆バインドポーズ取得
     * @return 行列配列
     */
    const std::vector<Matrix4>& GetGlobalInvBindPoses() const { return mGlobalInvBindPoses; }

protected:
    /**
     * @brief グローバル逆バインドポーズ計算
     */
    void ComputeGlobalInvBindPose();

private:
    /**
     * @brief ボーン配列
     */
    std::vector<Bone> mBones{};
    /**
     * @brief グローバル逆バインドポーズ配列
     */
    std::vector<Matrix4> mGlobalInvBindPoses{};
};
