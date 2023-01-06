#include "GameEngineJEC.h"

int main(int argc, char** argv)
{
	GameMain game;
	bool success = game.Initialize();
	if (success)
	{
		game.RunLoop();
	}
	game.Shutdown();
	return 0;
}
