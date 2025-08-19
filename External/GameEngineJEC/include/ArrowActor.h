// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

/**
 * @file ArrowActor.h
 * @brief 矢印（XYZ）アクター
 * @author Tomohiro Nozue
 */

#pragma once
#include "Actor.h"

/**
 * @brief XYZ軸矢印アクター
 */
class ArrowActor : public Actor
{
public:
    /**
     * @brief コンストラクタ
     * @param game Gameインスタンス
     * @param parent 親アクター
     */
    ArrowActor(class Game* game, Actor* parent = nullptr);

private:
    class ArrowComponent* mArrowComp;
};
