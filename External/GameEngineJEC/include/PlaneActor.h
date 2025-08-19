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
 * @brief 平面アクター
 */
class PlaneActor : public Actor
{
public:
    /**
     * @brief コンストラクタ
     * @param game Gameインスタンス
     * @param parent 親アクター
     */
    PlaneActor(class Game* game, Actor* parent = nullptr);

    /**
     * @brief 平面初期化
     * @param x 幅
     * @param y 奥行
     */
    void InitObject(float x, float y);

private:
    class MeshComponent* mMeshComp;
};
