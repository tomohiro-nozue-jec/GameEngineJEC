#include "GameEngineJEC.h"
#include "SpriteTestScene.h"
#include "GameScene.h"


//コンストラクター
SpriteTestScene::SpriteTestScene(Game* game) : Scene(game)
{
}

//デストラクター
SpriteTestScene::~SpriteTestScene()
{
}

//データのロード（シーン切り替え時の始めに実行）
void SpriteTestScene::LoadData()
{
	Scene::LoadData();

	// Load English text
	mGame->LoadText("Assets/English.gptext");

	mGame->GetRenderer()->SetIsDepthShadow(false);

	//TestSprite
	{
		auto a = mGame->SpawnActor<Actor>();
		a->SetName("Title");
		auto sc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		sc->SetTexture(img);
		sc->SetRect(64, 64);

		a->SetPosition(Vector3(100.f, 100.f, 0.f));
		a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(15.f)));
	}

	//TestSprite
	{
		auto a = mGame->SpawnActor<Actor>();
		a->SetName("Title");
		auto sc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		sc->SetTexture(img);
		sc->SetRect(256, 256, Vector2(0, 0), Vector2(1024 / 2, 768));
		a->SetPosition(Vector3(100.f, 100.f, 0.f));		
	}
}

//データのアンロード（シーン切り替え時の終わりに実行）
void SpriteTestScene::UnloadData()
{
	Scene::UnloadData();
}

//更新処理
void SpriteTestScene::UpdateGame()
{
	Scene::UpdateGame();
}

//更新処理（UpdateGame()がすべて終わった後に行われる）
void SpriteTestScene::UpdateAfterGame()
{
	Scene::UpdateAfterGame();
}

//画面出力
void SpriteTestScene::GenerateOutput()
{
	Scene::GenerateOutput();

	if (mGame->GetInputSystem()->GetActionMapingState("SceneNext") == EPressed) {
		mGame->SetScene(std::make_unique<SpriteTestScene>(mGame));
	}
}
