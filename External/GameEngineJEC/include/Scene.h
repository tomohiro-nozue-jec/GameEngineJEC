// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2021 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

#include <vector>
#include <SDL/SDL_types.h>


class Scene {
private:
	float mDeltaTime;
	Uint32 mTicksCount;

protected:
	class Game* mGame;
	std::vector<class PrintString*> mDebugPrints;

	// ƒVƒXƒeƒ€ŠÔ‚ğæ“¾‚µ‚Ä‚¨‚­
public:
	Scene(class Game* game);
	virtual ~Scene();

	// Œp³æ‚ÅÀ‘•‚³‚ê‚éŠÖ”.
	virtual void ProcessInput(const struct InputState& state);
	//virtual void HandleKeyPress(int key);
	virtual void UpdateGame();
	virtual void UpdateAfterGame();
	virtual void GenerateOutput();
	virtual void LoadData();
	virtual void UnloadData();
	float GetDeltaTime() { return mDeltaTime; }

};