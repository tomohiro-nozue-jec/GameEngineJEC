// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "MouseCursorActor.h"
#include "Game.h"
#include "Renderer.h"
#include "Texture.h"
#include "InputSystem.h"
#include "SpriteComponent.h"
#include "Collider2DComponent.h"
#include "RigidBody2DComponent.h"

/**
 * @brief マウスカーソルアクターのコンストラクタ
 */
MouseCursorActor::MouseCursorActor(Game* game, Actor* parent)
    : Actor(game, parent)
{
    SetName("MouseCursor");

    auto sc = CreateComponent<SpriteComponent>();
    auto img = GetGame()->GetRenderer()->GetTexture("Assets/Title.png");
    sc->SetTexture(img);
    sc->SetRect(10, 10);
    auto c2dc = CreateComponent<Collider2DComponent>();
    c2dc->SetIsTrigger(true);
    c2dc->InitCollisionObject(Vector3::Zero, 10, 10);

    auto rb2dc = CreateComponent<RigidBody2DComponent>();
    rb2dc->SetGravity(Vector2::Zero);
}