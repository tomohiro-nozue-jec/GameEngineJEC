#include "GameEngineJEC.h"

int main(int argc, char** argv)
{
	GameMain game;

	//前処理
	bool success = game.Initialize();

	//主処理
	if (success)
	{
		game.RunLoop();
	}

	//後処理
	game.Shutdown();

	return 0;
}
