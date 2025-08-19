#include "GameEngineJEC.h"
#include "GameScene.h"

//コンストラクター
GameScene::GameScene(Game* game) : Scene(game)
{
}

//デストラクター
GameScene::~GameScene()
{
}

//データのロード（シーン切り替え時の始めに実行）
void GameScene::LoadData()
{
	Scene::LoadData();

	//カメラの設定
	{
#if 0
		auto a = mGame->SpawnActor<Actor>();
		a->SetPosition(Vector3(-800.0f, 400.0f, 1200.0f));
		auto cm = a->CreateComponent<CameraComponent>();
		auto camPos = a->GetPosition();
		auto camTarget = Vector3(400, 500, 0);
		cm->SetLookAt(camPos, camTarget);
#else
		auto a = mGame->SpawnActor<Actor>();
		a->SetPosition(Vector3(-800.0f, 400.0f, 1200.0f));
		auto cm = a->CreateComponent<CameraComponent>();
		{
			auto target = mGame->SpawnActor<Actor>();
			target->SetPosition(Vector3(400, 500, 0));
			cm->SetTargetLookActor(target);
		}
#endif
	}

	//ライトの設定
	{
		//環境光
		mGame->GetRenderer()->SetAmbientLight(Vector3(0.4f, 0.4f, 0.4f));

		//平行光源
		DirectionalLight& dir = mGame->GetRenderer()->GetDirectionalLight();
		dir.mDirection = Vector3(0.0f, -0.707f, -0.707f);
		dir.mDiffuseColor = Vector3(0.78f, 0.88f, 1.0f);
		dir.mSpecColor = Vector3(0.8f, 0.8f, 0.8f);
	}

	//矢印モデルの読み込み
	{
		auto a = mGame->SpawnActor<ArrowActor>();
		a->SetScale(4.f);
	}
}

//データのアンロード（シーン切り替え時の終わりに実行）
void GameScene::UnloadData()
{
	Scene::UnloadData();
}

//更新処理
void GameScene::UpdateGame()
{
	Scene::UpdateGame();
}

//更新処理（UpdateGame()がすべて終わった後に行われる）
void GameScene::UpdateAfterGame()
{
	Scene::UpdateAfterGame();
}

//画面出力
void GameScene::GenerateOutput()
{
	Scene::GenerateOutput();

	if (mGame->GetInputSystem()->GetActionMapingState("SceneNext") == EPressed) {
		mGame->SetScene(std::make_unique<GameScene>(mGame));
	}
}
