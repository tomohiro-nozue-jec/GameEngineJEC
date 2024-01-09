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
#include "SampleGame00Scene.h"
#include "TitleScene.h"
#include "GameScene.h"
#include "SampleGame00Scene.h"
#include "Box2DTestScene.h"
#include "SpriteTestScene.h"

GameMain::GameMain():Game()
	, mScore(0)
{
	
}

bool GameMain::Initialize()
{
	Game::Initialize();

	SetScene(std::make_unique<SpriteTestScene>(this));

	return true;
}
