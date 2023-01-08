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
#include "BulletCollision\CollisionDispatch\btGhostObject.h"

GameScene::GameScene(Game* game) : Scene(game)
	, mpScoreString(nullptr)
	, mTimer(0)
{
	std::srand((unsigned int)time(NULL));
}

void GameScene::LoadData()
{
	// Load English text
	mGame->LoadText("Assets/English.gptext");

	//カメラの設定
	{
		auto a = new Actor(mGame);
		auto cm = new CameraComponent(a);
		auto camPos = Vector3(-800.0f, 0.0f, 800.0f);
		auto camTarget = Vector3(0, 0, 100.f);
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
		auto a = new CapsuleActor(mGame);
		a->SetName("Player");
		a->SetPosition(Vector3(-300.0f, 10.0f, 50.0f));
		auto scale = Vector3(50.0f, 50.0f, 100.0f);
		a->SetScale(scale);
#if 1
		auto ccc = new CharacterControllerComponent(a);
		ccc->InitCollisionObject(Vector3::Zero, scale.x / 2.f, scale.z);
		auto cc = ccc->GetBtCharacterController();
		if (cc) {
			cc->setGravity(btVector3(0, 0, -980.f));
			cc->setFallSpeed(10000.f);
			cc->getGhostObject()->setRestitution(0.f);
		}
#else
		auto ccc = new CapsuleColliderComponent(a, false);
		ccc->InitCollisionObject(Vector3::Zero, scale.x / 2.f, scale.z);
		auto rbc= new RigidBodyComponent(a);
		rbc->SetLinearFactor(Vector3::Zero);
#endif
		auto pc = new PlayerComponent(a);

		auto a2 = new ArrowActor(mGame, a);
		a2->SetName("Arrow");
		a2->SetScale(1.5f);
	}

	//Score
	mpScoreString = new PrintString(mGame);
	mpScoreString->SetString("得点");

	((GameMain*)mGame)->SetScore(0);
}

void GameScene::UnloadData()
{
	Scene::UnloadData();

	//Meshデータ削除
	mGame->GetRenderer()->UnloadMeshData("Assets/xyz_arrow_100.gpmesh");
	auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_cube_100.gpmesh");

	if (mpScoreString) delete mpScoreString;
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

	//敵のランダム生成
	if( (mTimer++)%30 == 0 )
	{
		auto a = new CubeActor(mGame);
		a->SetName("Enemy");
		a->SetPosition(Vector3(400.f, 300.f- rand()%600, 25.0f));
		a->SetScale(50.f);
		auto bcc = new BoxColliderComponent(a, false);
		bcc->InitCollisionObject(Vector3::Zero, Vector3(25.f, 25.f, 25.f));
		auto pc = new EnemyComponent(a);
	}

	//得点表示
	{
		char buffer[255];
		sprintf_s(buffer, 255, "得点 %4d", ((GameMain*)mGame)->GetScore());
		mpScoreString->SetString(buffer, Vector2(20.f, 20.f), Color::Red, 64);
	}
}