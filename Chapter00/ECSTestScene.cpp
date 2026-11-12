#include "GameEngineJEC.h"
#include "ECSTestScene.h"
#include <sstream>
#include <iomanip>


//コンストラクター
ECSTestScene::ECSTestScene(Game* game) : Scene(game)
{
}

//デストラクター
ECSTestScene::~ECSTestScene()
{
}

//データのロード（シーン切り替え時の始めに実行）
void ECSTestScene::LoadData()
{
	Scene::LoadData();

	//カメラの設定
	{
		auto a = mGame->SpawnActor<Actor>();
		auto cm = a->CreateComponent<CameraComponent>();

		//カメラの視点、注視点を設定する
		auto camPos = Vector3(-1500.0f, 1000.0f, 2400.0f*3);
		auto camTarget = Vector3(1200.0f, 2000.0f, 0.0f);

		//カメラの視点に移動
		cm->SetPosition(camPos);
		//注視点方向を向くようにアクターの回転を設定する
		cm->RotateToLookAt(camPos, camTarget);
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

	mCubeActors.reserve(kCubeCount);
	mCubeEntities.reserve(kCubeCount);
	mEcsBaseForwardSpeeds.reserve(kCubeCount);

	mComponentCubeActors.reserve(kComponentCubeCount);
	mComponentMoveComponents.reserve(kComponentCubeCount);
	mComponentBaseForwardSpeeds.reserve(kComponentCubeCount);

	// ECSモードとMoveComponentモードの切り替え
	// Fireボタンを押すと切り替わる
	// gridX * gridY = 10000個のキューブを生成する
	constexpr int gridX = 80;
	constexpr float spacing = 60.0f;

	//立方体モデルの読み込み（ECS + Hybrid
	for (size_t i = 0; i < kCubeCount; ++i)
	{
		const int xIndex = static_cast<int>(i % gridX);
		const int yIndex = static_cast<int>(i / gridX);

		const Vector3 spawnPos(
			xIndex * spacing,
			yIndex * spacing,
			0.0f);

		auto* cubeActor = mGame->SpawnActor<CubeActor>();
		cubeActor->SetExecutionMode(ExecutionMode::Hybrid);
		cubeActor->InitObject(40.0f, 40.0f, 40.0f);

		const Entity cubeEntity = mGame->SpawnEntity();
		cubeActor->BindEntity(cubeEntity);

		TransformData transformData{};
		transformData.Position = spawnPos;
		transformData.Scale = Vector3(1.0f, 1.0f, 1.0f);
		mGame->GetTransformDataPool().Assign(cubeEntity, transformData);

		const float speed = (xIndex % 2 == 0) ? 80.0f : -80.0f;
		VelocityData velocityData{};
		velocityData.Linear = Vector3(speed, 0.0f, 0.0f);
		velocityData.Angular = Vector3(0.0f, 0.0f, Math::Pi * 0.25f);
		mGame->GetVelocityDataPool().Assign(cubeEntity, velocityData);

		cubeActor->SetPosition(transformData.Position);
		cubeActor->SetScale(transformData.Scale);

		mCubeActors.emplace_back(cubeActor);
		mCubeEntities.emplace_back(cubeEntity);
		mEcsBaseForwardSpeeds.emplace_back(speed);
	}

	// MoveComponent比較用キューブ
	for (size_t i = 0; i < kComponentCubeCount; ++i)
	{
		const int xIndex = static_cast<int>(i % gridX);
		const int yIndex = static_cast<int>(i / gridX);

		const Vector3 spawnPos(
			xIndex * spacing,
			yIndex * spacing,
			-500.0f);

		auto* cubeActor = mGame->SpawnActor<CubeActor>();
		cubeActor->SetExecutionMode(ExecutionMode::Hybrid);
		cubeActor->InitObject(40.0f, 40.0f, 40.0f);
		cubeActor->SetPosition(spawnPos);

		auto* moveComp = cubeActor->CreateComponent<MoveComponent>();
		const float speed = (xIndex % 2 == 0) ? 80.0f : -80.0f;
		moveComp->SetAngularSpeed(0.0f);
		moveComp->SetForwardSpeed(0.0f);

		mComponentCubeActors.emplace_back(cubeActor);
		mComponentMoveComponents.emplace_back(moveComp);
		mComponentBaseForwardSpeeds.emplace_back(speed);
	}
}

//データのアンロード（シーン切り替え時の終わりに実行）
void ECSTestScene::UnloadData()
{
	for (const Entity& entity : mCubeEntities)
	{
		if (mGame->IsEntityAlive(entity))
		{
			mGame->DestroyEntity(entity);
		}
	}
	mCubeEntities.clear();
	mCubeActors.clear();
	mEcsBaseForwardSpeeds.clear();

	mComponentMoveComponents.clear();
	mComponentCubeActors.clear();
	mComponentBaseForwardSpeeds.clear();

	Scene::UnloadData();
}

//更新処理
void ECSTestScene::UpdateGame()
{
	Scene::UpdateGame();

	// ECSモードとMoveComponentモードの切り替え
	if (mGame->GetInputSystem()->GetActionMapingState("Fire") == EPressed)
	{
		mUseEcsMode = !mUseEcsMode;

		
		auto& velocityPool = mGame->GetVelocityDataPool();
		for (size_t i = 0; i < mCubeEntities.size() && i < mEcsBaseForwardSpeeds.size(); ++i)
		{
			const Entity& cubeEntity = mCubeEntities[i];
			if (!velocityPool.Has(cubeEntity))
			{
				continue;
			}

			auto& velocity = velocityPool.Get(cubeEntity);
			if (mUseEcsMode)
			{
				velocity.Linear.x = mEcsBaseForwardSpeeds[i];
				velocity.Angular = Vector3(0.0f, 0.0f, Math::Pi * 0.25f);
			}
			else
			{
				velocity.Linear.x = 0.0f;
				velocity.Angular = Vector3::Zero;
			}
		}

		for (size_t i = 0; i < mComponentMoveComponents.size() && i < mComponentBaseForwardSpeeds.size(); ++i)
		{
			MoveComponent* moveComp = mComponentMoveComponents[i];
			if (!moveComp)
			{
				continue;
			}

			if (mUseEcsMode)
			{
				moveComp->SetForwardSpeed(0.0f);
				moveComp->SetAngularSpeed(0.0f);
			}
			else
			{
				moveComp->SetForwardSpeed(mComponentBaseForwardSpeeds[i]);
				moveComp->SetAngularSpeed(Math::Pi * 0.25f);
			}
		}
	}

	// ECSモードの場合、MovementSystemを使用してTransformDataとVelocityDataを更新
	if (mUseEcsMode)
	{
		// MovementSystemを使用してTransformDataとVelocityDataを更新
		mMovementSystem.Update(
			mGame->GetTransformDataPool(),
			mGame->GetVelocityDataPool(),
			GetDeltaTime());
	}

	auto& transformPool = mGame->GetTransformDataPool();
	auto& velocityPool = mGame->GetVelocityDataPool();

	constexpr float xMin = -400.0f;
	constexpr float xMax = 4000.0f;

	if (mUseEcsMode)
	{
		// ECSモードでは、TransformDataを使用してCubeActorの位置を更新
		for (size_t i = 0; i < mCubeActors.size() && i < mCubeEntities.size(); ++i)
		{
			CubeActor* cubeActor = mCubeActors[i];
			const Entity& cubeEntity = mCubeEntities[i];
			if (!cubeActor || !mGame->IsEntityAlive(cubeEntity) || !transformPool.Has(cubeEntity))
			{
				continue;
			}

			const TransformData& transformData = transformPool.Get(cubeEntity);
			//結局、Hybridモードであっても、TransformDataの値をCubeActorに反映させる必要がある
			//むしろコスパが悪い、、、今回は時間がないので、あれだけど
			cubeActor->SetPosition(transformData.Position);
			cubeActor->SetRotation(transformData.Rotation);
			cubeActor->SetScale(transformData.Scale);
			cubeActor->ComputeWorldTransform();

			if (velocityPool.Has(cubeEntity))
			{
				auto& velocity = velocityPool.Get(cubeEntity);
				if (transformData.Position.x > xMax)
				{
					velocity.Linear.x = -Math::Abs(velocity.Linear.x);
				}
				else if (transformData.Position.x < xMin)
				{
					velocity.Linear.x = Math::Abs(velocity.Linear.x);
				}
			}
		}
	}
	else
	{
		// MoveComponentモードでは、MoveComponentを使用してCubeActorの位置を更新
		for (size_t i = 0; i < mComponentCubeActors.size() && i < mComponentMoveComponents.size(); ++i)
		{
			CubeActor* cubeActor = mComponentCubeActors[i];
			MoveComponent* moveComp = mComponentMoveComponents[i];
			if (!cubeActor || !moveComp)
			{
				continue;
			}

			const float x = cubeActor->GetPosition().x;
			if (x > xMax)
			{
				moveComp->SetForwardSpeed(-Math::Abs(moveComp->GetForwardSpeed()));
			}
			else if (x < xMin)
			{
				moveComp->SetForwardSpeed(Math::Abs(moveComp->GetForwardSpeed()));
			}
		}
	}

	if (mDebugPrint)
	{
		std::ostringstream oss;
		oss << (mUseEcsMode ? "Mode: ECS" : "Mode: MoveComponent")
			<< " | "
			<< std::fixed << std::setprecision(2) << (GetDeltaTime() * 1000.0f) << " ms/frame";
		mDebugPrint->SetString(oss.str(), Vector2(0.f, 32.f), Color::Red, 32);
	}
}

//更新処理（UpdateGame()がすべて終わった後に行われる）
void ECSTestScene::UpdateAfterGame()
{
	Scene::UpdateAfterGame();
}

//画面出力
void ECSTestScene::GenerateOutput()
{
	Scene::GenerateOutput();

	if (mGame->GetInputSystem()->GetActionMapingState("SceneNext") == EPressed) {
		mGame->SetScene(std::make_unique<ECSTestScene>(mGame));
	}
}
