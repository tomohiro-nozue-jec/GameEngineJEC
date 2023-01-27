
// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "GameEngineJEC.h"

#include "SampleGame00Scene.h"
#include "GameScene.h"
#include "TitleScene.h"
#include "BarActor.h"
#include "BlockScriptComponent.h"

SampleGame00Scene::SampleGame00Scene(Game* game) : Scene(game)
	,mpBar(nullptr)
{
}


void SampleGame00Scene::LoadData()
{
	// Load English text
	mGame->LoadText("Assets/English.gptext");

	mGame->GetRenderer()->SetIsDepthShadow(false);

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

	//壁
	{
		//左
		auto a = mGame->SpawnActor<CubeActor>();
		a->SetPosition(Vector3(0.f, -180.f, 200.f));
		a->SetScale(Vector3(20.f, 20.f, 400.f));
		auto bcm = a->CreateComponent<BoxColliderComponent>();
		bcm->InitCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
		bcm->SetFriction(0.f);
		bcm->SetRestitution(1.f);

		//右
		a = mGame->SpawnActor<CubeActor>();
		a->SetPosition(Vector3(0.f, 180.f, 200.f));
		a->SetScale(Vector3(20.f, 20.f, 400.f));
		bcm = a->CreateComponent<BoxColliderComponent>();
		bcm->InitCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
		bcm->SetFriction(0.f);
		bcm->SetRestitution(1.f);

		//天井
		a = mGame->SpawnActor<CubeActor>();
		a->SetPosition(Vector3(0.f, 0.f, 400.f));
		a->SetScale(Vector3(20.f, 380.f, 20.f));
		bcm = a->CreateComponent<BoxColliderComponent>();
		bcm->InitCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
		bcm->SetFriction(0.f);
		bcm->SetRestitution(1.f);

		//プッシャー
		a = mGame->SpawnActor<CubeActor>();
		a->SetPosition(Vector3(0.f, 0.f, -100.f));
		a->SetScale(Vector3(1000.f, 1000.f, 20.f));
		bcm = a->CreateComponent<BoxColliderComponent>();
		bcm->SetIsTrigger(true);
		bcm->InitCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
		bcm->SetFriction(0.f);
		bcm->SetRestitution(1.f);
	}

	//Player
	{
		mpBar = mGame->SpawnActor<BarActor>();
	}

	//ブロック
	{
		int numY = 7;
		int numZ = 7;
		for (int z = 0; z < numZ; z++) {
			for (int y = 0; y < numY; y++) {
				auto a = mGame->SpawnActor<CubeActor>();
				a->SetPosition(Vector3(0.f, 40.f * (y - numY / 2), z * 20.f + 220.f));
				a->SetScale(Vector3(15.f, 35.f, 15.f));
				auto bcm = a->CreateComponent<BoxColliderComponent>();
				bcm->InitCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
				bcm->SetFriction(0.f);
				bcm->SetRestitution(1.0f);
				auto bscm = a->CreateComponent<BlockScriptComponent>();
				//gc->mDelegate.connect(boost::bind(&A::MethodA, &objA, _1, _2));
				bscm->mDestroy.connect( boost::bind(&GameMain::AddScore, (GameMain*)mGame, _1));
			}
		}
	}

	//Score
	mpScoreString = new PrintString( mGame);
	mpScoreString->SetString("得点");

	((GameMain*)mGame)->SetScore(0);


}

void SampleGame00Scene::UnloadData()
{
	Scene::UnloadData();

	if (mpScoreString) delete mpScoreString;
}

void SampleGame00Scene::UpdateGame()
{
	Scene::UpdateGame();

	if (mGame->GetInputSystem()->GetActionMapingState("Fire") == EPressed) 
	{
		//ボール
		auto a = mGame->SpawnActor<SphereActor>();
		a->SetPosition(mpBar->GetPosition() + Vector3(0, 0, 20.f));
		a->SetScale(Vector3(10.f, 10.f, 10.f));
		a->SetName( "ball");
		auto bcm = a->CreateComponent<SphereColliderComponent>();
		bcm->InitCollisionObject(Vector3::Zero, 5.f);
		bcm->SetFriction(0.2f);
		bcm->SetRestitution(1.f);
		auto rb = a->CreateComponent<RigidBodyComponent>();
		rb->SetLinearFactor(Vector3(0.f, 1.f, 1.f));
		rb->SetGravity(Vector3(0, 0.f, 0.f));
		rb->ApplyForce(Vector3(0.f, 100000.f, 60000.f));
	}

	{
		char buffer[255];
		sprintf_s(buffer, 255, "得点 %4d", ((GameMain*)mGame)->GetScore());
		mpScoreString->SetString(buffer, Vector2(20.f, 20.f), Color::Red, 64);
	}
}

void SampleGame00Scene::GenerateOutput()
{
	Scene::GenerateOutput();

	if (mGame->GetInputSystem()->GetActionMapingState("SceneNext") == EPressed) {
		mGame->SetScene(std::make_unique<TitleScene>(mGame));
	}
}