#include "GameEngineJEC.h"

#include "TitleScene.h"
#include "GameScene.h"
#include "SampleGame00Scene.h"
#include "SampleComponent.h"

TitleScene::TitleScene(Game* game) : Scene(game)
{
}

void TitleScene::LoadData()
{
	Scene::LoadData();

	// Load English text
	mGame->LoadText("Assets/English.gptext");

	mGame->GetRenderer()->SetIsDepthShadow(false);

	//タイトルロゴ
	{
		auto a = mGame->SpawnActor<Actor>();
		a->SetName("Title");
		auto sc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		sc->SetTexture(img);
		//sc->SetRect(img->GetWidth(), img->GetHeight());
		sc->SetRect(1024, 768);
	}
}

void TitleScene::UnloadData()
{
	Scene::UnloadData();
}

void TitleScene::GenerateOutput()
{
	Scene::GenerateOutput();

	if (mGame->GetInputSystem()->GetActionMapingState("SceneNext") == EPressed) {
		mGame->SetScene(std::make_unique<GameScene>(mGame));
		//mGame->SetScene(std::make_unique<TitleScene>(mGame));
	}
}