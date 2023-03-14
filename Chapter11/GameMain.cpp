// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
//
// Add SceneManager By Tomohiro Nozue
// ----------------------------------------------------------------

#include "GameEngineJec.h"
#include "GameScene.h"

GameMain::GameMain():Game()
{
}

bool GameMain::Initialize()
{
	Game::Initialize();

	SetScene(std::make_unique<GameScene>(this));
#if 0
	{
        dtNavMesh* navMesh = CreateNavMesh(1.0f, 2.0f, 3.0f, 4.0f, 5.0f);
	}
#endif

	return true;
}
