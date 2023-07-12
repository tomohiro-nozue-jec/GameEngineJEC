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
	float mTimeDilation;
	Uint32 mTicksCount;

protected:
	class Game* mGame;
	std::vector<class PrintString*> mDebugPrints;

	// システム時間を取得しておく
public:
	Scene(class Game* game);
	virtual ~Scene();

	// 継承先で実装される関数.
	virtual void UpdateGame();
	virtual void UpdateAfterGame();
	virtual void GenerateOutput();
	virtual void LoadData() {};
	virtual void UnloadData();
	float GetDeltaTime() { return mDeltaTime; }
	void SetTimeDilation(float timeDilation) { mTimeDilation = timeDilation; }

};
