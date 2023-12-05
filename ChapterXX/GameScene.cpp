#include "GameEngineJEC.h"

#include "GameScene.h"
#include "PlayerActor.h"
#include "GoalActor.h"
#include "AmplitudeComponent.h"
#include "EnemyAIStateMachine.h"
#include "PlayerComponent.h"


GameScene::GameScene(Game* game) : Scene(game)
	, mAngle(0.f)
	, mFollowActor(nullptr)
{
}

void GameScene::LoadData()
{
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
		a->SetScale(1.f);
		a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		auto mc = a->CreateComponent<MeshComponent>();
		auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_arrow_100.gpmesh");
		mc->SetMesh(mesh);
	}

	//床
	{
		auto a = mGame->SpawnActor <PlaneActor>();
		a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		a->SetScale(Vector3(1000.0f, 1000.0f, 1.0f));
		auto ccm = a->CreateComponent<PlaneColliderComponent>();
		ccm->InitCollisionObject(Vector3::Zero, Vector2( 500.f, 500.f));
		ccm->SetRestitution(0.75f);
	}

	//Move Floor
	{
		auto a = mGame->SpawnActor<CubeActor>();
		a->SetPosition(Vector3(500.f, 0.f, 100.f));
		a->SetScale(Vector3(300.0f, 300.0f, 40.0f));
		auto ccm = a->CreateComponent<BoxColliderComponent>();
		ccm->InitCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
		auto acc = a->CreateComponent<AmplitudeComponent>();
		acc->SetAmpitude( Vector3::UnitZ * 100.f);
		acc->SetFrequency(0.1f);
	}

	{
		auto a = mGame->SpawnActor<CubeActor>();
		a->SetPosition(Vector3(900.f, 0.f, 200.f));
		a->SetScale(Vector3(300.0f, 300.0f, 40.0f));
		auto ccm = a->CreateComponent<BoxColliderComponent>();
		ccm->InitCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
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
#if 0
		auto acc = a->CreateComponent<AmplitudeComponent>();
or3::UnitY * 100.f);		acc->SetAmpitude(Vector3::UnitY * 100.f);
		acc->SetFrequency(0.2f);
#else
		auto mc= a->CreateComponent<MoveComponent>();
		mc->SetAngularSpeed(Math::Pi*0.2);	
#endif
		{
			auto aa = mGame->SpawnActor<CapsuleActor>(a);
			aa->SetName("HogeHoge");
			aa->SetPosition(Vector3(0.f, 200.f, 100.f));
			aa->InitObject(50.f, 100.f);
			auto ccc = aa->CreateComponent<CapsuleColliderComponent>();
			ccc->InitCollisionObject(Vector3::Zero , 50.f, 100.f);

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

	//敵
	{
		auto a = mGame->SpawnActor<SphereActor>();
		a->SetPosition(Vector3(0.f, 0.f, 50.f));
		a->SetScale(50.0f);
		//AIコントローラーコンポーネントの生成
		auto aiCtrlComp = a->CreateComponent<AIControllerComponent>();
		aiCtrlComp->CreateStateMachine<EnemyAI00>();
		aiCtrlComp->CreateStateMachine<EnemyAI01>();
		aiCtrlComp->SetParam("TargetActor", mFollowActor);
		aiCtrlComp->ChangeState("AI01");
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
