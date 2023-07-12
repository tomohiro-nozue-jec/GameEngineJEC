#pragma once
#include "GameEngineJEC.h"

// タイトルシーン内での処理を行うクラス.
class SampleGame00Scene : public Scene {
private:
	// Game-specific code
	class BarActor * mpBar;
	class PrintString* mpScoreString;

public:
	SampleGame00Scene(class Game* game);
	void LoadData()override;
	void UnloadData() override;
	void UpdateGame()override;
	void GenerateOutput()override;
};
