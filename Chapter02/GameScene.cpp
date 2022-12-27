// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "GameEngineJEC.h"

#include "GameScene.h"

GameScene::GameScene(Game* game) : Scene(game)
	, mAngle(0.f)
{
}

void GameScene::LoadData()
{
	// Load English text
	mGame->LoadText("Assets/English.gptext");

	//カメラの設定
	{
		auto a = new Actor(mGame);
		auto cm = new CameraComponent(a);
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
		auto a = new ArrowActor(mGame);
		a->SetScale(4.f);
	}

	// キューブプリミティブ
	{
		auto a = new Actor(mGame);
		auto mc = new MeshComponent(a);
		auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_cube_100.gpmesh");
		mc->SetMesh(mesh);
	}

#if	0
	// キューブプリミティブ
	{
		for (int i = 0; i < 5; i++) {
			pACubes[i] = new Actor(mGame);
			pACubes[i]->SetPosition(Vector3(0.0f, 120.f * i, 0.0f));
			auto mc = new MeshComponent(pACubes[i]);
			auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_cube_100.gpmesh");
			mc->SetMesh(mesh);
		}

		pACubes[0]->SetPosition(Vector3(0.f, Math::Cos(Math::ToRadians(mAngle)) * 600.f, Math::Sin(Math::ToRadians(mAngle)) * 600.f));
	}
#endif

}

void GameScene::UnloadData()
{
	Scene::UnloadData();

	//Meshデータ削除
	mGame->GetRenderer()->UnloadMeshData("Assets/xyz_arrow_100.gpmesh");
	auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_cube_100.gpmesh");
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

#if 0
	mAngle += 90.f * this->GetDeltaTime();
	pACubes[0]->SetPosition(Vector3(0.f, Math::Cos(Math::ToRadians(mAngle)) * 600.f, Math::Sin(Math::ToRadians(mAngle)) * 600.f));
#endif
}