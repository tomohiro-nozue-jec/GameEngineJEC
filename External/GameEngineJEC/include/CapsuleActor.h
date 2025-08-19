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
 * @brief カプセル形状アクター
 */
class CapsuleActor : public Actor
{
public:
    /**
     * @brief コンストラクタ
     * @param game Gameインスタンス
     * @param parent 親アクター
     */
    CapsuleActor(class Game* game, Actor* parent = nullptr);

    /**
     * @brief カプセル形状初期化
     * @param radius 半径
     * @param height 高さ
     */
    void InitObject(float radius, float height);

private:
    class MeshComponent* mSphereTopMeshComp;
    class MeshComponent* mSphereBottomMeshComp;
    class MeshComponent* mCylinderMeshComp;
};
