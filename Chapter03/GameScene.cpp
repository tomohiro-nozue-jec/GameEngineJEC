// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "GameEngineJEC.h"

#include "GameScene.h"
#include "PlayerActor.h"
#include "GoalActor.h"
#include "AmplitudeComponent.h"



GameScene::GameScene(Game* game) : Scene(game)
	, mAngle(0.f)
	, mFollowActor(nullptr)
{
}

void GameScene::LoadData()
{
	// Load English text
	mGame->LoadText("Assets/English.gptext");

	// Different camera actors
	{
		mFollowActor = new PlayerActor(mGame);
	}

	//ライトの設定
	{
		//環境光
		mGame->GetRenderer()->SetAmbientLight(Vector3(0.2f, 0.2f, 0.2f));

		//平行光源
		DirectionalLight& dir = mGame->GetRenderer()->GetDirectionalLight();
		dir.mDirection = Vector3(-0.207f, -0.6f, -0.707f);
		dir.mDiffuseColor = Vector3(1.0f, 1.0f, 1.0f);
		dir.mSpecColor = Vector3(0.8f, 0.8f, 0.8f);
	}

	//矢印モデルの読み込み
	{
		auto a = new Actor(mGame);
		a->SetScale(1.f);
		a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		auto mc = new MeshComponent(a);
		auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_arrow_100.gpmesh");
		mc->SetMesh(mesh);
	}

	//床
	{
		auto a = new PlaneActor(mGame);
		a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		a->SetScale(Vector3(1000.0f, 1000.0f, 1.0f));
		auto ccm = new PlaneColliderComponent(a, false);
		ccm->InitCollisionObject(Vector3::Zero, Vector2( 500.f, 500.f));
		ccm->SetRestitution(0.75f);
	}

	//Move Floor
	{
		auto a = new CubeActor(mGame);
		a->SetPosition(Vector3(500.f, 0.f, 100.f));
		a->SetScale(Vector3(300.0f, 300.0f, 40.0f));
		auto ccm = new BoxColliderComponent(a, false);
		ccm->InitCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
		auto acc = new AmplitudeComponent(a);
		acc->SetAmpitude( Vector3::UnitZ * 100.f);
		acc->SetFrequency(0.1f);
	}
	{
		auto a = new CubeActor(mGame);
		a->SetPosition(Vector3(900.f, 0.f, 200.f));
		a->SetScale(Vector3(300.0f, 300.0f, 40.0f));
		auto ccm = new BoxColliderComponent(a, false);
		ccm->InitCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
		auto acc = new AmplitudeComponent(a);
		acc->SetAmpitude(Vector3::UnitZ * 100.f);
		acc->SetFrequency(0.2f);
	}

	//Goal
	{
		auto a = new GoalActor(mGame);
	}


	//Rotation Wall
	{
		auto a = new CubeActor(mGame);
		a->SetPosition(Vector3(0.f, 0.f, 100.f));
		a->SetScale(Vector3(10.0f, 250.0f, 200.0f));
		auto ccm = new BoxColliderComponent(a, false);
		ccm->InitCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
		auto mcm = new MoveComponent(a);
		mcm->SetAngularSpeed(1.f);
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

	if (mGame->GetInputSystem()->GetActionMapingState("Fire") == EPressed)
	{
		auto vec = mFollowActor->GetForward();
		auto pos = mFollowActor->GetPosition();
		pos.z += 100.f;
		{
			auto a = new SphereActor(mGame);
			auto stk = new SelfKillTimerScriptComponent(a);
			a->SetPosition(pos + vec * 100.f);
			a->SetScale(50.f);
			auto scm = new SphereColliderComponent(a, false);
			scm->InitCollisionObject(Vector3::Zero, 25.f);
			scm->SetFriction(0.9f);
			auto rb = new RigidBodyComponent(a);
			rb->InitRigitBody();
			rb->ApplyForce(vec * 10.f, Vector3::Zero);
		}
	}
}