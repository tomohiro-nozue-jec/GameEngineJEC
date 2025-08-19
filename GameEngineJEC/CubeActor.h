// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Actor.h"

/**
 * @brief 立方体アクター
 */
class CubeActor : public Actor
{
public:
    /**
     * @brief コンストラクタ
     * @param game Gameインスタンス
     * @param parent 親アクター
     */
    CubeActor(class Game* game, Actor* parent = nullptr);

    /**
     * @brief 立方体初期化
     * @param x 幅
     * @param y 高さ
     * @param z 奥行
     */
    void InitObject(float x, float y, float z);

private:
    class MeshComponent* mMeshComp;
};
