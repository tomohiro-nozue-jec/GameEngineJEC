// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// 
// Add SceneManager By Tomohiro Nozue
// ----------------------------------------------------------------

#pragma once
#include "Game.h"

class GameMain : public Game {
public:
	GameMain();
	bool Initialize() override;

	void SetScore(int score) { mScore = score; }
	void AddScore(int score) { mScore += score; }
	int GetScore() { return mScore; }

private:
	int mScore;
};
