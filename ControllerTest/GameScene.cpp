#include "GameEngineJEC.h"
#include "GameScene.h"
#include "EnemyComponent.h"
#include "EnemyPatrolAIStateMachine.h"
#include "EnemyAttackAIStateMachine.h"
#include "EnemyIdleAIStateMachine.h"
#include "EnemyChaseAIStateMachine.h"
#include "PlayerControllerActor.h"
#include "MyCharacterMoveComponent.h"
#include "AIControllerActor.h"
#include "InputComponent.h"
#include "MyPlayerControllerActor.h"
#include "PlayerActor.h"
#include "EnemyActor.h"


GameScene::GameScene(Game* game) : Scene(game)
, mpScoreString(nullptr)
, mpPlayerCtrlActor(nullptr)
, mpAICtrlActors(nullptr)
{
}

void GameScene::LoadData()
{	Scene::LoadData();

	//カメラの設定
	{
		auto a = mGame->SpawnActor<Actor>();
		auto cm = a->CreateComponent<CameraComponent>();
		cm->SetPosition(Vector3(-800.0f, 0.0f, 800.0f));
		cm->SetRotation(Quaternion(Vector3::UnitY, Math::ToRadians(45.f)));

	}

	//ライトの設定1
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

	// 床
	{
		auto a = mGame->SpawnActor<PlaneActor>();
		a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		a->InitObject(1000.f, 1000.f);
		auto pcc = a->CreateComponent<PlaneColliderComponent>();
		pcc->InitCollisionObject(Vector3::Zero, 1000.f, 1000.f);
		pcc->SetRestitution(0.75f);
	}

	// プレイヤーコントローラーアクターの生成
	{
		mpPlayerCtrlActor = mGame->SpawnActor<MyPlayerControllerActor>();
	}

	// AIコントローラーアクターの生成
	for (int i = 0; i < 3; i++) {
		//AIコントローラーの生成
		{
			mpAICtrlActors[i] = mGame->SpawnActor<AIControllerActor>();

			//AI用ステートマシンの生成&登録
			mpAICtrlActors[i]->CreateStateMachine<EnemyIdleAIStateMachine>();
			mpAICtrlActors[i]->CreateStateMachine<EnemyPatrolAIStateMachine>();
			mpAICtrlActors[i]->CreateStateMachine<EnemyChaseAIStateMachine>();
			mpAICtrlActors[i]->CreateStateMachine<EnemyAttackAIStateMachine>();

			//AI用パラメータ設定
			mpAICtrlActors[i]->SetParam("TargetActorName", std::string("Player1"));

			//AI用初期ステート設定
			mpAICtrlActors[i]->ChangeState("EnemyIdleAIStateMachine");
		}

		// カプセルプリミティブ(敵)
		{
			auto e = mGame->SpawnActor<EnemyActor>();

			e->InitCollisionObject();
			e->SetGravity(Vector3(0, 0, -980.f));
			e->SetFallSpeed(10000.f);
			e->SetRestitution(0.f);
			e->SetForwardSpeed(100.f);
			e->SetAngularSpeed(90.f);

			e->SetPosition(Vector3(rand() % 201 + 100.f, rand() % 601 - 300.f, 25.0f));
			e->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(180.f)));

			//AIコントローラーを持たせる
			mpAICtrlActors[i]->Possess(e);
		}
	}

	// カプセルプリミティブ(プレイヤー)
	for (int i = 0; i < 2; i++) {
		auto a = mGame->SpawnActor<PlayerActor>();
		a->SetPosition(Vector3(-400.0f, i * 200 - 100.f, 50.0f));

		auto ccc = a->CreateComponent<CapsuleColliderComponent>();
		ccc->InitCollisionObject(Vector3::Zero, 25.f, 100.f);

		a->InitCollisionObject();
		a->SetGravity(Vector3(0, 0, -980.f));
		a->SetFallSpeed(10000.f);
		a->SetRestitution(0.f);
		a->SetForwardSpeed(200.f);
		a->SetAngularSpeed(90.f);

		if (i == 0)
			a->SetName("Player1");
		else
			a->SetName("Player2");

		//プレイヤーコントローラーを持たせる
		if (i == 0)
			mpPlayerCtrlActor->Possess(a);
	}

	//Score
	mpScoreString = mGame->CreatePrintString();
	mpScoreString->SetString("得点", Vector2(40.f, 40.f), Color::Yellow, 64);

	static_cast<GameMain*>(mGame)->SetScore(0);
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

	if (mGame->GetInputSystem()->GetState().Keyboard.GetKeyState(SDL_SCANCODE_1) == EPressed) {
		//プレイヤーコントローラーを持たせる
		mpPlayerCtrlActor->UnPossess();
		auto a= mGame->FindActor("Player1");
		if(a)
			mpPlayerCtrlActor->Possess(static_cast<PawnActor*>(a));
	}
	if (mGame->GetInputSystem()->GetState().Keyboard.GetKeyState(SDL_SCANCODE_2) == EPressed) {
		//プレイヤーコントローラーを持たせる
		mpPlayerCtrlActor->UnPossess();
		auto a = mGame->FindActor("Player2");
		if (a)
			mpPlayerCtrlActor->Possess(static_cast<PawnActor*>(a));
	}

	//得点表示
	{
		char buffer[255];
		sprintf_s(buffer, 255, "得点 %4d", static_cast<GameMain*>(mGame)->GetScore());
		mpScoreString->SetString(buffer, Vector2(40.f, 40.f), Color::Red, 64);
	}
}
