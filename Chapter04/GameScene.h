#pragma once
#include "GameEngineJEC.h"

// タイトルシーン内での処理を行うクラス.
class GameScene : public Scene {
private:
	Actor* mpCube;

	Actor* mpCubes[5];
	float mAngle;

public:
	GameScene(class Game* game);
	void LoadData()override;
	void UnloadData() override;
	void GenerateOutput()override;
	void UpdateGame() override;

};