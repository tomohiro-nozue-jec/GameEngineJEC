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
		auto a = mGame->SpawnActor<Actor>();
		a->SetPosition(Vector3(-800.0f, 400.0f, 1200.0f));

		//カメラの注視点を設定する
		auto camPos = a->GetPosition();
		auto camTarget = Vector3(400, 500, 0);
		auto cm = a->CreateComponent<CameraComponent>();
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

	//カメラと原点の間にテストでCubeを配置する
	{
#if 1
		auto a = mGame->SpawnActor<CubeActor>();
		a->InitObject(50.f, 2000.f, 1500.f);
		a->SetPosition(Vector3(-300.0f, 0.0f, 0.0f));

		auto bcc = a->CreateComponent<BoxColliderComponent>();
		bcc->InitCollisionObject(Vector3::Zero, 50.f, 2000.f, 1500.f);
#endif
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
