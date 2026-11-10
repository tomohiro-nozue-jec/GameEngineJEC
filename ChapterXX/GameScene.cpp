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
		a->InitObject(1000.f, 1000.f);
		a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));

		auto pcc = a->CreateComponent<PlaneColliderComponent>();
		pcc->InitCollisionObject(Vector3::Zero, 1000.f, 1000.f);
		pcc->SetRestitution(0.75f);
	}

	//Move Floor
	{
		auto a = mGame->SpawnActor<CubeActor>();
		a->InitObject(300.f, 300.f, 40.f);
		a->SetPosition(Vector3(500.f, 0.f, 100.f));

		auto bcc = a->CreateComponent<BoxColliderComponent>();
		bcc->InitCollisionObject(Vector3::Zero, 300.f, 300.f, 40.f);

		auto acc = a->CreateComponent<AmplitudeComponent>();
		acc->SetAmplitude(Vector3::UnitZ * 100.f);
		acc->SetFrequency(0.1f);
	}

	{
		auto a = mGame->SpawnActor<CubeActor>();
		a->InitObject(100.f, 300.f, 40.f);
		a->SetPosition(Vector3(900.f, 0.f, 200.f));

		auto bcc = a->CreateComponent<BoxColliderComponent>();
		bcc->InitCollisionObject(Vector3::Zero, 100.f, 300.f, 40.f);

		auto acc = a->CreateComponent<AmplitudeComponent>();
		acc->SetAmplitude(Vector3::UnitZ * 100.f);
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
		a->InitObject(50.f, 100.f);
		a->SetPosition(Vector3(0.f, 0.f, 100.f));
		a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(90.f)));

		auto ccc = a->CreateComponent<CapsuleColliderComponent>();
		ccc->InitCollisionObject(Vector3::Zero, 50.f, 100.f);

		auto mc = a->CreateComponent<MoveComponent>();
		mc->SetAngularSpeed(Math::Pi * 0.05);

		{
			auto aa = mGame->SpawnActor<CubeActor>(a);
			aa->SetName("HogeHoge");
			aa->InitObject(100.f, 100.f, 200.f);
			aa->SetPosition(Vector3(0.f, 100.f, 100.f));

			auto bcc = aa->CreateComponent<BoxColliderComponent>();
			bcc->InitCollisionObject(Vector3::Zero, 100.f, 100.f, 200.f);
			{
				auto aaa = mGame->SpawnActor<CubeActor>(aa);
				aaa->SetName("FugaFuga");
				aaa->InitObject(100.f, 100.f, 200.f);
				aaa->SetPosition(Vector3(0.f, 100.f, 100.f));

				auto bccc = aaa->CreateComponent<BoxColliderComponent>();
				bccc->InitCollisionObject(Vector3::Zero, 100.f, 100.f, 200.f);
				{
					auto aaaa = mGame->SpawnActor<CubeActor>(aaa);
					aaaa->SetName("UhoUho");
					aaaa->InitObject(100.f, 100.f, 200.f);
					aaaa->SetPosition(Vector3(0.f, 100.f, 100.f));

					auto bcccc = aaaa->CreateComponent<BoxColliderComponent>();
					bcccc->InitCollisionObject(Vector3::Zero, 100.f, 100.f, 200.f);

					auto rbc = aaaa->CreateComponent<RigidBodyComponent>();
					rbc->SetMass(0.f);
				}
			}
		}
	}

	{
		auto a = mGame->SpawnActor<CapsuleActor>();
		a->SetName("Hoge:CapsuleActor");
		a->InitObject(50.f, 100.f);
		a->SetPosition(Vector3(0.f, -300.f, 100.f));

		auto ccc = a->CreateComponent<CapsuleColliderComponent>();
		ccc->InitCollisionObject(Vector3::Zero, 50.f, 100.f);
		ccc->SetName("Hoge:CapsuleColliderComponent");

		auto cmc = a->CreateComponent<CharacterMoveComponent>();
		cmc->InitCollisionObject();
		cmc->SetGravity(Vector3(0, 0, -980.f));
		cmc->SetFallSpeed(100.f);
		cmc->SetWalkDirection(Vector3(01.f, 0, 0));
		cmc->SetName("Hoge:CharacterMoveComponent");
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
