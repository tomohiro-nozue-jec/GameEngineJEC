// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "BoneTransform.h"

/**
 * @brief ボーン変換を行列に変換
 * @return 変換後の行列
 */
Matrix4 BoneTransform::ToMatrix() const
{
    Matrix4 rot = Matrix4::CreateFromQuaternion(mRotation);
    Matrix4 trans = Matrix4::CreateTranslation(mTranslation);
    return rot * trans;
}

/**
 * @brief 2つのボーン変換を補間
 * @param a 開始ボーン変換
 * @param b 終了ボーン変換
 * @param f 補間係数(0.0～1.0)
 * @return 補間後のボーン変換
 */
BoneTransform BoneTransform::Interpolate(const BoneTransform& a, const BoneTransform& b, float f)
{
    BoneTransform retVal;
    retVal.mRotation = Quaternion::Slerp(a.mRotation, b.mRotation, f);
    retVal.mTranslation = Vector3::Lerp(a.mTranslation, b.mTranslation, f);
    return retVal;
}
