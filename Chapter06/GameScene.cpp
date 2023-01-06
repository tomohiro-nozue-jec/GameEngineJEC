// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "GameEngineJEC.h"

#include "GameScene.h"
#include "PlayerComponent.h"
#include "EnemyComponent.h"

GameScene::GameScene(Game* game) : Scene(game)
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

	// 平面
	{
		auto a = new PlaneActor(mGame);
		a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		a->SetScale(Vector3(1000.0f, 1000.0f, 1000.0f));
		auto spcc = new PlaneColliderComponent(a, false);
		spcc->InitCollisionObject(Vector3::Zero, Vector2(500.f, 500.f));
		spcc->SetRestitution(0.75f);
	}

	// スフィア（球）プリミティブ(プレイヤー)
	{
		auto a = new SphereActor(mGame);
		a->SetName("Player");
		a->SetPosition(Vector3(0.0f, 10.0f, 100.0f));
		a->SetScale(100.f);
		auto bcc = new SphereColliderComponent(a, false);
		bcc->InitCollisionObject(Vector3::Zero, 50.f);
		bcc->SetFriction(0.9f);
		auto rbc = new RigidBodyComponent(a);
		auto pc = new PlayerComponent(a);
	}

	// キューブ（立方体）プリミティブ(敵)
	{
		for (int e = 0; e < 3; e++) {
			auto a = new CubeActor(mGame);
			a->SetPosition(Vector3( 300.f, 300.f*e-300.f, 50.0f));
			a->SetScale(100.f);
			auto bcc = new BoxColliderComponent(a, false);
			bcc->InitCollisionObject(Vector3::Zero, Vector3(50.f, 50.f, 50.f));
			bcc->SetFriction(0.9f);
			auto rbc = new RigidBodyComponent(a);
			auto pc = new EnemyComponent(a);
		}
	}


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
}