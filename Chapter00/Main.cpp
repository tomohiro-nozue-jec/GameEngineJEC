#include "GameEngineJEC.h"

int main(int argc, char** argv)
{
	GameMain game;

	//‘Oˆ—
	bool success = game.Initialize();

	//åˆ—
	if (success)
	{
		game.RunLoop();
	}

	//Œãˆ—
	game.Shutdown();

	return 0;
}
