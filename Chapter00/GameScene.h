#pragma once
#include "GameEngineJEC.h"

// タイトルシーン内での処理を行うクラス.
class GameScene : public Scene {
private:
	// Game-specific code
	rxcpp::composite_subscription mEventSub;

public:
	GameScene(class Game* game);
	void LoadData()override;
	void UnloadData() override;	
	void GenerateOutput()override;
};
