#include "GameEngineJEC.h"
#include "GameScene.h"
#include "PlayerComponent.h"
#include "EnemyComponent.h"
#include "SelfKillTimerComponent.h"
#include "EnemyAIStateMachine.h"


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
		auto a = mGame->SpawnActor<Actor>();
		auto cm = a->CreateComponent<CameraComponent>();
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
		auto a = mGame->SpawnActor<ArrowActor>();
		a->SetScale(4.f);
	}

	// 平面
	{
		auto a = mGame->SpawnActor<PlaneActor>();
		a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		a->SetScale(Vector3(1000.0f, 1000.0f, 1000.0f));
		auto spcc = a->CreateComponent<PlaneColliderComponent>();
		spcc->InitCollisionObject(Vector3::Zero, Vector2(500.f, 500.f));
		spcc->SetRestitution(0.75f);
	}

	// プレイヤー
	{
		auto a = mGame->SpawnActor<CapsuleActor>();
		a->SetName("Player");
		a->SetPosition(Vector3(-300.0f, 10.0f, 50.0f));
		auto scale = Vector3(50.0f, 50.0f, 100.0f);
		a->SetScale(scale);

		auto ccc = a->CreateComponent<CharacterControllerComponent>();
		ccc->InitCollisionObject(Vector3::Zero, scale.x / 2.f, scale.z);
		ccc->SetGravity(Vector3(0, 0, -980.f));
		ccc->SetFallSpeed(10000.f);
		ccc->SetRestitution(0.f);
		auto pc = a->CreateComponent<PlayerComponent>();

		auto ac = a->CreateComponent<ArrowComponent>();
		ac->SetPosition(Vector3(25.f, 0.f, 0.f));
	}

	//Score
	mpScoreString = new PrintString(mGame);
	mpScoreString->SetString("得点");

	((GameMain*)mGame)->SetScore(0);
}

void GameScene::UnloadData()
{
	Scene::UnloadData();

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
	if ((mTimer++) % 120 == 0)
	{
		auto a = mGame->SpawnActor<CapsuleActor>();
		a->SetName("Enemy");
		a->SetPosition(Vector3(400.f, 300.f - rand() % 600, 25.0f));
		a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(180.f)));
		auto scale = Vector3(50.0f, 50.0f, 50.0f);
		a->SetScale(scale);

		auto ccc = a->CreateComponent<CharacterControllerComponent>();
		ccc->InitCollisionObject(Vector3::Zero, scale.x / 2.f, scale.z);
		ccc->SetGravity(Vector3(0, 0, -980.f));
		ccc->SetFallSpeed(10000.f);
		ccc->SetRestitution(0.f);

		auto skc = a->CreateComponent<SelfKillTimerComponent>();
		skc->mLifeTimer = 60 * 15;

		//AIコントローラーコンポーネントの生成
		auto aiCtrComp = a->CreateComponent<AIControllerComponent>();
		aiCtrComp->RegisterState(new EnemyAiPatrol(aiCtrComp, a));
		aiCtrComp->RegisterState(new EnemyAiAttack(aiCtrComp, a));

		aiCtrComp->SetParam("TargetActorName", std::string("Player"));
		aiCtrComp->ChangeState("Patrol");

		auto ec = a->CreateComponent<EnemyComponent>();
		ec->mTargetPos = a->GetForward() * 1000.f;

		auto period = std::chrono::milliseconds(200);
		ec->mRxObservableDead
			.subscribe([this](int score) {
			((GameMain*)mGame)->AddScore(score);
			mGame->SetTimeDilation(0.3f);
		});
		ec->mRxObservableDead
			.delay(period, rxcpp::observe_on_new_thread())
			.subscribe([this](int score) {
				mGame->SetTimeDilation(1.0);
		});

		auto ac = a->CreateComponent<ArrowComponent>();
		ac->SetScale(Vector3(0.25f, 0.25f, 0.25f));
		ac->SetPosition(Vector3(25.f, 0.f, 0.f));
	}

	//得点表示
	{
		char buffer[255];
		sprintf_s(buffer, 255, "得点 %4d", ((GameMain*)mGame)->GetScore());
		mpScoreString->SetString(buffer, Vector2(20.f, 20.f), Color::Red, 64);
	}
}