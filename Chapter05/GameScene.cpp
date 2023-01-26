// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "GameEngineJEC.h"

#include "GameScene.h"
#include "MoveTestComponent.h"

GameScene::GameScene(Game* game) : Scene(game)
{
}

void GameScene::LoadData()
{
	// Load English text
	mGame->LoadText("Assets/English.gptext");

	//カメラの設定
	{
		auto a = mGame->SpawnActor<Actor>();
		auto cm = a->CreateComponent<CameraComponent>();
		auto camPos = Vector3(-800.0f, 400.0f, 1200.0f);
		auto camTarget = Vector3(400, 500, 0);
		Matrix4 view = Matrix4::CreateLookAt(camPos, camTarget, Vector3::UnitZ);
		cm->SetViewMatrix(view);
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

	// キューブプリミティブ
	{
		auto a = mGame->SpawnActor<CubeActor>();
		a->SetScale(100);
		auto mtc = a->CreateComponent<MoveTestComponent>();
		mtc->SetForwardSpeed(50.f);
		mtc->SetAngularSpeed(Math::ToRadians(45.f));
		mtc->SetLifeTimer(5.f);
	}
}

void GameScene::UnloadData()
{
	Scene::UnloadData();
}

void GameScene::GenerateOutput()
{
	Scene::GenerateOutput();

	if (mGame->GetInputSystem()->GetActionMapingState("SceneNext") == EPressed) {
		mGame->SetScene(std::make_unique<GameScene>(mGame));
	}
}

void GameScene::UpdateGame()
{
	Scene::UpdateGame();
}