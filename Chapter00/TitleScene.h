#pragma once
#include "GameEngineJEC.h"

// タイトルシーン内での処理を行うクラス.
class TitleScene : public Scene {
private:
	// Game-specific code

public:
	TitleScene(class Game* game);
	void LoadData()override;
	void UnloadData() override;
	void GenerateOutput()override;

};
