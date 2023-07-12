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

	return true;
}
