// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

#include "Scene.h"

// タイトルシーン内での処理を行うクラス.
class SampleGame00Scene : public Scene {
private:
	// Game-specific code

public:

	SampleGame00Scene(class Game* game);
	void LoadData()override;
	void UnloadData() override;
	void GenerateOutput()override;

	void AddPlane(class PlaneActor* plane);
	void RemovePlane(class PlaneActor* plane);

};