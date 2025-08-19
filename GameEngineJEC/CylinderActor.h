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
 * @brief 円柱アクター
 */
class CylinderActor : public Actor
{
public:
    /**
     * @brief コンストラクタ
     * @param game Gameインスタンス
     * @param parent 親アクター
     */
    CylinderActor(class Game* game, Actor* parent = nullptr);

    /**
     * @brief 円柱初期化
     * @param radius 半径
     * @param height 高さ
     */
    void InitObject(float radius, float height);

private:
    class MeshComponent* mMeshComp;
};
