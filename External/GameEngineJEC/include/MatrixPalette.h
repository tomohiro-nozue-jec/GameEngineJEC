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
 * @brief スケルトンアニメーション用の最大ボーン数
 */
constexpr size_t MAX_SKELETON_BONES = 128;

/**
 * @brief ボーン行列パレット
 */
struct MatrixPalette
{
    /**
     * @brief ボーンごとの変換行列
     */
    Matrix4 mEntry[MAX_SKELETON_BONES]{};
};
