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
 * @brief 球体アクター
 */
class SphereActor : public Actor
{
public:
    /**
     * @brief コンストラクタ
     * @param game Gameインスタンス
     * @param parent 親アクター
     */
    SphereActor(class Game* game, Actor* parent = nullptr);

    /**
     * @brief 球体初期化
     * @param radius 半径
     */
    void InitObject(float radius);

private:
    class MeshComponent* mMeshComp;
};
