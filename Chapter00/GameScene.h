// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "GameEngineJEC.h"

// タイトルシーン内での処理を行うクラス.
class GameScene : public Scene {
private:
	// Game-specific code
	class FollowActor* mFollowActor;

public:
	GameScene(class Game* game);
	void LoadData()override;
	void UnloadData() override;
	void GenerateOutput()override;
	void UpdateGame() override;

	class FollowActor* GetPlayer() { return mFollowActor; }

};