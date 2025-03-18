#include "GameEngineJEC.h"

#include "GameScene.h"
#include "PlayerActor.h"
#include "GoalActor.h"
#include "AmplitudeComponent.h"
#include "PlayerComponent.h"


GameScene::GameScene(Game* game) : Scene(game)
	, mAngle(0.f)
	, mFollowActor(nullptr)
{
}

void GameScene::LoadData()
{
	Scene::LoadData();

	// Different camera actors
	{
		auto a = mGame->SpawnActor<PlayerActor>();
		a->CreateComponent<PlayerComponent>();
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
		auto a = mGame->SpawnActor<Actor>();
		a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		auto mc = a->CreateComponent<MeshComponent>();
		auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_arrow_100.gpmesh");
		mc->SetMesh(mesh);
	}

	//床
	{
		auto a = mGame->SpawnActor <PlaneActor>();
		a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		a->InitObject(1000.f, 1000.f);
		auto pcc = a->CreateComponent<PlaneColliderComponent>();
		pcc->InitCollisionObject(Vector3::Zero, 1000.f, 1000.f);
		pcc->SetRestitution(0.75f);
	}

#if 0
	//Move Floor
	{
		auto a = mGame->SpawnActor<CubeActor>();
		a->SetPosition(Vector3(500.f, 0.f, 100.f));
		a->InitObject(300.f, 300.f, 40.f);
		auto bcc = a->CreateComponent<BoxColliderComponent>();
		bcc->InitCollisionObject(Vector3::Zero, 300.f, 300.f, 40.f);
		auto acc = a->CreateComponent<AmplitudeComponent>();
		acc->SetAmpitude( Vector3::UnitZ * 100.f);
		acc->SetFrequency(0.1f);
	}
	{
		auto a = mGame->SpawnActor<CubeActor>();
		a->SetPosition(Vector3(900.f, 0.f, 200.f));
		a->InitObject(100.f, 300.f, 40.f);
		auto bcc = a->CreateComponent<BoxColliderComponent>();
		bcc->InitCollisionObject(Vector3::Zero, 100.f, 300.f, 40.f);
		auto acc = a->CreateComponent<AmplitudeComponent>();
		acc->SetAmpitude(Vector3::UnitZ * 100.f);
		acc->SetFrequency(0.2f);
	}

	//Goal
	{
		auto a = mGame->SpawnActor<GoalActor>();
	}

	//Rotation Wall
	{
		auto a = mGame->SpawnActor<CapsuleActor>();
		a->SetName("FugaFuga");
		a->SetPosition(Vector3(0.f, 0.f, 100.f));
		a->InitObject(50.f, 100.f);
		auto ccc = a->CreateComponent<CapsuleColliderComponent>();
		ccc->InitCollisionObject(Vector3::Zero, 50.f, 100.f);
		auto mc= a->CreateComponent<MoveComponent>();
		mc->SetAngularSpeed(Math::Pi*0.2);	

		{
			auto aa = mGame->SpawnActor<CubeActor>(a);
			aa->SetName("HogeHoge");
			aa->SetPosition(Vector3(0.f, 200.f, 100.f));
			aa->InitObject(100.f, 100.f, 200.f);
			auto bcc = aa->CreateComponent<BoxColliderComponent>();
			bcc->InitCollisionObject(Vector3::Zero , 100.f, 100.f, 200.f);

			{
				auto aaa = mGame->SpawnActor<CapsuleActor>(aa);
				aaa->SetName("HogeHoge");
				aaa->SetPosition(Vector3(0.f, 200.f, 100.f));
				aaa->InitObject(50.f, 100.f);
				auto ccc = aaa->CreateComponent<CapsuleColliderComponent>();
				ccc->InitCollisionObject(Vector3::Zero, 50.f, 100.f);
			}
		}
	}
#endif
	{
		auto a = mGame->SpawnActor<CapsuleActor>();
		a->SetName("Hoge:CapsuleActor");
		a->SetPosition(Vector3(0.f, -300.f, 100.f));
		a->InitObject(50.f, 100.f);

#if 1
		auto cc = a->CreateComponent<CapsuleColliderComponent>();
		cc->InitCollisionObject(Vector3::Zero, 50.f, 100.f);
		cc->SetName("Hoge:CapsuleColliderComponent");

		auto ccc = a->CreateComponent<CharacterMoveComponentEx>();
		ccc->InitCollisionObject();
		ccc->SetGravity(Vector3(0, 0, -980.f));
		ccc->SetFallSpeed(100.f);
		ccc->SetWalkDirection(Vector3(01.f, 0, 0));
		ccc->SetName("Hoge:CharacterMoveComponentEx");
#else
		auto ccc = a->CreateComponent<CharacterMoveComponent>();
		ccc->InitCollisionObject(Vector3::Zero, 50.f, 100.f);
		ccc->SetGravity(Vector3(0, 0, -980.f));
		ccc->SetFallSpeed(10000.f);
		ccc->SetWalkDirection(Vector3(01.f, 0, 0));
		ccc->SetName("Hoge:CharacterMoveComponent");
#endif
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
