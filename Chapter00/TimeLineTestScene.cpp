#include "GameEngineJEC.h"
#include "TimeLineTestScene.h"


//コンストラクター
TimeLineTestScene::TimeLineTestScene(Game* game) : Scene(game)
{
}

//デストラクター
TimeLineTestScene::~TimeLineTestScene()
{
}

//データのロード（シーン切り替え時の始めに実行）
void TimeLineTestScene::LoadData()
{
	Scene::LoadData();

	//Arrow
	{
		auto a = mGame->SpawnActor<Actor>();
		a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		auto mc = a->CreateComponent<MeshComponent>();
		auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_arrow_100.gpmesh");
		mc->SetMesh(mesh);
	}

	//Camera
	{
		auto a = mGame->SpawnActor<Actor>();
		a->SetPosition(Vector3(-600.0f, 00.0f, 250.0f));
		auto cm = a->CreateComponent<CameraComponent>();

		auto camPos = a->GetPosition();
		auto camTarget = Vector3(0, 0, 200);

		// 注視点方向を向くようにアクターの回転を設定する（UE5のSpringArm/Cameraと同じ考え方）
		Vector3 forward = (camTarget - camPos);
		forward.Normalize();
		a->RotateToNewForward(forward);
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

	{
		auto a = mGame->SpawnActor<CubeActor>();
		a->SetScale(100.0f);
		auto tlc= a->CreateComponent<TimeLineComponent>();
		tlc->AddFloatTrack("ScaleX");
		tlc->SetCurveType("ScaleX", CurveType::EaseInOut);
		tlc->SetDuration(5.f);
		tlc->SetLooping(true);
		// floatトラックにキーフレーム追加
		tlc->AddKeyframeToFloatTrack("ScaleX", 0.0f, 0.0f);
		tlc->AddKeyframeToFloatTrack("ScaleX", 2.5f, 100.0f);
		tlc->AddKeyframeToFloatTrack("ScaleX", 5.0f, 0.0f);
		tlc->AddCallbackToFloatTrack("ScaleX", [a](float value) {
			a->SetPosition(Vector3(0.0, value, 0.0f));
			});
		tlc->Play();
	}
}

//データのアンロード（シーン切り替え時の終わりに実行）
void TimeLineTestScene::UnloadData()
{
	Scene::UnloadData();
}

//更新処理
void TimeLineTestScene::UpdateGame()
{
	Scene::UpdateGame();
}

//更新処理（UpdateGame()がすべて終わった後に行われる）
void TimeLineTestScene::UpdateAfterGame()
{
	Scene::UpdateAfterGame();
}

//画面出力
void TimeLineTestScene::GenerateOutput()
{
	Scene::GenerateOutput();

	if (mGame->GetInputSystem()->GetActionMapingState("SceneNext") == EPressed) {
		mGame->SetScene(std::make_unique<TimeLineTestScene>(mGame));
	}
}
