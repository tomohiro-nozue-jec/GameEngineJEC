#include "GameEngineJEC.h"
#include "GameScene.h"
#include "PlayerComponent.h"
#include "EnemyComponent.h"
#include "EnemyPatrolAIStateMachine.h"
#include "EnemyAttackAIStateMachine.h"
#include "EnemyIdleAIStateMachine.h"
#include "EnemyChaseAIStateMachine.h"
#include "PlayerControllerActor.h"
#include "AIControllerActor.h"
#include "InputComponent.h"

//↓↓↓　ライブラリ化したら、GameEngineJEC.hに記述するので削除予定
#include "PawnActor.h"
//↑↑↑　ライブラリ化したら、GameEngineJEC.hに記述するので削除予定

GameScene::GameScene(Game* game) : Scene(game)
, mpScoreString(nullptr)
{
}

void GameScene::LoadData()
{
	Scene::LoadData();

	//カメラの設定
	{
		auto a = mGame->SpawnActor<Actor>();
		auto cm = a->CreateComponent<CameraComponent>();
		auto camPos = Vector3(-800.0f, 0.0f, 800.0f);
		auto camTarget = Vector3(0, 0, 100.f);
		cm->SetLookAt(camPos, camTarget);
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

	//プレイヤーコントローラーアクターの生成
	{
		mpPlayerCtrlActor = mGame->SpawnActor<PlayerControllerActor>();
		mpPlayerCtrlActor->SetForwardSpeed(200.f);
		mpPlayerCtrlActor->SetAngularSpeed(45.f);
	}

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
			mpAICtrlActors[i]->SetParam("TargetActorName", std::string("Player"));

			//AI用初期ステート設定
			mpAICtrlActors[i]->ChangeState("EnemyIdleAIStateMachine");
		}

		// カプセルプリミティブ(敵)
		{
			mpEnemies[i] = mGame->SpawnActor<PawnActor>();
			mpEnemies[i]->SetName("Enemy");
			mpEnemies[i]->SetPosition(Vector3(rand() % 201 + 100.f, rand() % 601 - 300.f, 25.0f));
			mpEnemies[i]->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(180.f)));
			mpEnemies[i]->InitCollisionObject(Vector3::Zero, 25.f, 100.f);
			mpEnemies[i]->SetGravity(Vector3(0, 0, -980.f));
			mpEnemies[i]->SetFallSpeed(10000.f);
			mpEnemies[i]->SetRestitution(0.f);

			//AIコントローラーを持たせる
			mpAICtrlActors[i]->Possess(mpEnemies[i]);

			//エネミーコンポーネントの生成
			auto ec = mpEnemies[i]->CreateComponent<EnemyComponent>();

			//エネミーが死んだ時にスコア加算を登録
			ec->mRxObservableDead.subscribe(
				[this](int score) {
					((GameMain*)mGame)->AddScore(score);
				}
			);

			//矢印コンポーネントの生成
			auto ac = mpEnemies[i]->CreateComponent<ArrowComponent>();

			auto a = mGame->SpawnActor<CapsuleActor>(mpEnemies[i]);
			a->InitObject(25.f, 100.f);
		}
	}

#if 1
	// カプセルプリミティブ(プレイヤー)
	for (int i = 0; i < 2; i++) {
		mpPlayers[i] = mGame->SpawnActor<PawnActor>();
		mpPlayers[i]->SetName("Player");
		mpPlayers[i]->SetPosition(Vector3(-400.0f, i * 200 - 100.f, 50.0f));
		mpPlayers[i]->InitCollisionObject(Vector3::Zero, 25.f, 100.f);
		mpPlayers[i]->SetGravity(Vector3(0, 0, -980.f));
		mpPlayers[i]->SetFallSpeed(10000.f);

		//プレイヤーコントローラーを持たせる
		if (i == 0)
			mpPlayerCtrlActor->Possess(mpPlayers[i]);

		auto pc = mpPlayers[i]->CreateComponent<PlayerComponent>();

		auto ac = mpPlayers[i]->CreateComponent<ArrowComponent>();

		auto a = mGame->SpawnActor<CapsuleActor>(mpPlayers[i]);
		a->SetName("DebugCollision");
		a->InitObject(25.f, 100.f);
	}
#else
	// カプセルプリミティブ(プレイヤー)
	for (int i = 0; i < 2; i++) {
		mpPlayers[i] = mGame->SpawnActor<PawnActor>();
		mpPlayers[i]->SetName("Player");
		mpPlayers[i]->SetPosition(Vector3(-400.0f, i * 200 - 100.f, 50.0f));
		mpPlayers[i]->InitCollisionObject(Vector3::Zero, Vector3(50.f, 50.f, 100.f));
		mpPlayers[i]->SetGravity(Vector3(0, 0, -980.f));
		mpPlayers[i]->SetFallSpeed(10000.f);

		//プレイヤーコントローラーを持たせる
		if (i == 0)
			mpPlayerCtrlActor->Possess(mpPlayers[i]);

		auto ac = mpPlayers[i]->CreateComponent<ArrowComponent>();

		auto a = mGame->SpawnActor<CubeActor>(mpPlayers[i]);
		a->SetName("DebugCollision");
		a->InitObject(50.f, 50.f, 100.f);

		auto pc = mpPlayers[i]->CreateComponent<PlayerComponent>();
	}
#endif

	//Score
	mpScoreString = mGame->CreatePrintText();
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
		mpPlayerCtrlActor->Possess(mpPlayers[0]);
	}
	if (mGame->GetInputSystem()->GetState().Keyboard.GetKeyState(SDL_SCANCODE_2) == EPressed) {
		//プレイヤーコントローラーを持たせる
		mpPlayerCtrlActor->UnPossess();
		mpPlayerCtrlActor->Possess(mpPlayers[1]);
	}

	//得点表示
	{
		char buffer[255];
		sprintf_s(buffer, 255, "得点 %4d", static_cast<GameMain*>(mGame)->GetScore());
		mpScoreString->SetString(buffer, Vector2(40.f, 40.f), Color::Red, 64);
	}
}
