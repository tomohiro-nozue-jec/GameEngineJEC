#pragma once
#include "GameEngineJEC.h"

// タイトルシーン内での処理を行うクラス.
class GameScene : public Scene {
private:
	class PrintString* mpScoreString;

	class MyPlayerControllerActor* mpPlayerCtrlActor;
	class AIControllerActor* mpAICtrlActors[3];

	class PlayerActor* mpPlayers[2];
	class PawnActor* mpEnemies[3];

public:
	GameScene(class Game* game);
	void LoadData()override;
	void UnloadData() override;
	void GenerateOutput()override;
	void UpdateGame() override;

};
