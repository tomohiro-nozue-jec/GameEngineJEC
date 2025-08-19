// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "BoneTransform.h"
#include <vector>
#include <string>

/**
 * @brief アニメーションデータを管理するクラス
 */
class Animation
{
public:
    /**
     * @brief アニメーションデータをファイルから読み込む
     * @param fileName ファイル名
     * @return 成功時true
     */
    bool Load(const std::string& fileName);

    /**
     * @brief ボーン数を取得
     */
    size_t GetNumBones() const { return mNumBones; }
    /**
     * @brief フレーム数を取得
     */
    size_t GetNumFrames() const { return mNumFrames; }
    /**
     * @brief アニメーション全体の長さ（秒）を取得
     */
    float GetDuration() const { return mDuration; }
    /**
     * @brief 1フレームあたりの長さ（秒）を取得
     */
    float GetFrameDuration() const { return mFrameDuration; }

    /**
     * @brief 指定時刻のグローバルポーズ行列を取得
     * @param[out] outPoses 各ボーンの行列
     * @param[in] inSkeleton 対象スケルトン
     * @param[in] inTime 時刻（0.0f～mDuration）
     */
    void GetGlobalPoseAtTime(std::vector<Matrix4>& outPoses, const class Skeleton* inSkeleton, float inTime) const;
private:
    /** @brief ボーン数 */
    size_t mNumBones;
    /** @brief フレーム数 */
    size_t mNumFrames;
    /** @brief アニメーション全体の長さ（秒） */
    float mDuration;
    /** @brief 1フレームあたりの長さ（秒） */
    float mFrameDuration;
    /**
     * @brief 各ボーン・各フレームの変換情報
     * 外側vector: ボーン、内側vector: フレーム
     */
    std::vector<std::vector<BoneTransform>> mTracks;
};
