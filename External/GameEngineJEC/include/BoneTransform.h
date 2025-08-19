// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "JecMath.h"

/**
 * @brief ボーンの変換（回転＋平行移動）を表す
 */
class BoneTransform
{
public:
    /** @brief 回転（クォータニオン） */
    Quaternion mRotation;
    /** @brief 平行移動ベクトル */
    Vector3 mTranslation;

    /**
     * @brief 行列に変換
     * @return 4x4行列
     */
    Matrix4 ToMatrix() const;

    /**
     * @brief 2つのボーン変換を補間
     * @param a 補間元
     * @param b 補間先
     * @param f 補間係数(0.0～1.0)
     * @return 補間結果
     */
    static BoneTransform Interpolate(const BoneTransform& a, const BoneTransform& b, float f);
};
