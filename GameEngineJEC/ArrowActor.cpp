// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "ArrowActor.h"
#include "ArrowComponent.h"
#include "Game.h"
#include "Renderer.h"
#include "Mesh.h"

/**
 * @brief 矢印アクターのコンストラクタ
 */
ArrowActor::ArrowActor(Game* game, Actor* parent)
    : Actor(game, parent)
{
    mArrowComp = CreateComponent<ArrowComponent>();
}
