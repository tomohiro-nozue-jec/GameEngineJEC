#include "GameEngineJEC.h"

#include "GameScene.h"
#include "TitleScene.h"
#include "SampleGame00Scene.h"
#include "PlayerActor.h"
#include "PlayerComponent.h"
#include "TestComponent.h"

#include "HelloGameAbility.h"
#include "JumpGameAbility.h" // 追加

GameScene::GameScene(Game* game) : Scene(game)
{
}


void GameScene::LoadData()
{
	Scene::LoadData();

	new HUD(mGame);

	mGame->GetRenderer()->SetIsDepthShadow(true);

	// Create actors
	{
		//矢印モデルの読み込み
		{
			auto a = mGame->SpawnActor<ArrowActor>();
			a->SetScale(4.f);
		}

		// Create actors
		Actor* a = nullptr;
		Quaternion q;

		//Effekseer test
#if 1
		{
			char efks[][255] = {
				"Assets/Effekseer/PowerUp.efk",
				"Assets/Effekseer/MagicFire2.efk",
				//"Assets/Effekseer/snowstorm.efk",
				"Assets/Effekseer/MagmaEffect.efk",
				"Assets/Effekseer/MagicHeal2.efk",
			};
			a = mGame->SpawnActor<Actor>();
			a->SetPosition(Vector3(200.0f, -200.0f, 100.0f));
			a->SetScale(30.f);
			Quaternion inc(Vector3::UnitX, 1.f);
			for (int i = 0; i < sizeof(efks)/sizeof(efks[0]); i++) {
				auto ec = a->CreateComponent<EffectComponent>();
				ec->SetEffect(mGame->GetEffectSystem()->GetEffect(efks[i]));
			}
		}
#endif

		// Different camera actors
		{
			auto a= mGame->SpawnActor<PlayerActor>();
			a->SetName("Player");
			a->CreateComponent<PlayerComponent>();

			auto asc = a->CreateComponent<AbilitySystemComponent>();

			// MP初期登録（共有リソース）
			asc->GetAttributeSet().Register("MP", 100.0f);

			// 入力タグ定義
			const GameplayTag helloInputTag  = TagManager::Get().RegisterTag("Input.Hello");
			const GameplayTag hello2InputTag = TagManager::Get().RegisterTag("Input.Hello2");
			const GameplayTag jumpInputTag   = TagManager::Get().RegisterTag("Input.Jump");

			// HelloAbility (ASCキャプチャ)
			GameplayAbilitySpec::AbilityFactory helloFactory = [asc]()
				{
					return std::make_unique<HelloAbility>(asc);
				};
			asc->AddAbilitySpec(helloFactory, 1, helloInputTag);

			// Hello2Ability
			GameplayAbilitySpec::AbilityFactory hello2Factory = [asc]()
				{
					return std::make_unique<Hello2Ability>(asc);
				};
			asc->AddAbilitySpec(hello2Factory, 1, hello2InputTag);


			// JumpAbility ファクトリ（Actorをキャプチャ）
			GameplayAbilitySpec::AbilityFactory jumpFactory = [a]()
				{
					return std::make_unique<JumpGameAbility>(a);
				};
			asc->AddAbilitySpec(jumpFactory, 1, jumpInputTag);

			// 行動可能タグ
			asc->GrantTag("State.CanAct");
		}

		// Physics Test
		{
			{
				auto a = mGame->SpawnActor<SphereActor>();
				a->SetName("Sphere2");
				a->InitObject(50.f);
				auto scm = a->CreateComponent<SphereColliderComponent>();
				scm->InitCollisionObject(Vector3::Zero, 50.f);
				scm->SetFriction(0.9f);
				a->SetPosition(Vector3(450.0f, 10.0f, 50.0f));
				auto rb = a->CreateComponent<RigidBodyComponent>();
			}
			{
				auto a = mGame->SpawnActor<SphereActor>();
				a->SetName("Sphere1");
				a->InitObject(50.f);
				auto scm = a->CreateComponent<SphereColliderComponent>();
				scm->InitCollisionObject(Vector3::Zero, 50.f);
				scm->SetFriction(0.9f);
				a->SetPosition(Vector3(0.0f, 10.0f, 50.0f));
			}
		}

		{
			{
				auto a = mGame->SpawnActor<CylinderActor>();
				a->InitObject(100.f, 300.f);
				auto ccm = a->CreateComponent<CylinderColliderComponent>();
				ccm->InitCollisionObject(Vector3::Zero, 100.f, 300.f);
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				a->SetPosition(Vector3(0.0f, -400.0f, 700.0f));
				auto rb = a->CreateComponent<RigidBodyComponent>();
			}
			{
				auto a = mGame->SpawnActor<CylinderActor>();
				a->InitObject(20.0f,100.0f);
				auto ccm = a->CreateComponent<CylinderColliderComponent>();
				ccm->InitCollisionObject(Vector3::Zero, 20.0f,100.0f);
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				a->SetPosition(Vector3(0.0f, -400.0f, 500.0f));
				auto rb = a->CreateComponent<RigidBodyComponent>();
			}

			{
				auto a = mGame->SpawnActor<SphereActor>();
				a->InitObject(50.f);
				auto ccm = a->CreateComponent<SphereColliderComponent>();
				ccm->InitCollisionObject(Vector3::Zero, 50.f);
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				a->SetPosition(Vector3(0.0f, -400.0f, 200.0f));
				auto rb = a->CreateComponent<RigidBodyComponent>();
			}
		}
		{
			{
				auto a = mGame->SpawnActor<CapsuleActor>();
				a->InitObject(100.0f, 300.0f);
				auto ccm = a->CreateComponent<CapsuleColliderComponent>();
				ccm->InitCollisionObject(Vector3::Zero, 100.0f, 300.0f);
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				a->SetPosition(Vector3(0.0f, 400.0f, 600.0f));
				auto rb = a->CreateComponent<RigidBodyComponent>();
			}
			{
				auto a = mGame->SpawnActor<SphereActor>();
				a->InitObject(50.f);
				auto ccm = a->CreateComponent<SphereColliderComponent>();
				ccm->InitCollisionObject(Vector3::Zero, 50.f);
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				a->SetPosition(Vector3(0.0f, 410.0f, 200.0f));
				auto rb = a->CreateComponent<RigidBodyComponent>();
			}
		}

		{
			auto a = mGame->SpawnActor<PlaneActor>();
			a->InitObject(100000.f, 100000.f);
			auto ccm = a->CreateComponent<StaticPlaneColliderComponent>();
			ccm->InitCollisionObject(Vector3::Zero, Vector3::UnitZ, 1);
			ccm->SetRestitution(0.75f);
			a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		}

		//アニメーションの検証用
		{
			auto a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200.0f, 0.f));
			a->SetScale(100.f);
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_JumpDownArmature_mixamo.com_Layer0.003.gpanim"));
		}
		{
			a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200+150.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_JumpUpArmature_mixamo.com_Layer0.001.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			auto a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200+300.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_KickArmature_mixamo.com_Layer0.008.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			auto a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200 + 450.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_PunchArmature_mixamo.com_Layer0.007.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			auto a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200 + 600.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_KneelingDownArmature_mixamo.com_Layer0.005.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			auto a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200 + 750.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_runArmature_mixamo.com_Layer0.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			auto a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200 + 900.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_WalkArmature_mixamo.com_Layer0.009.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			auto a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200 + 1050.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_FallDownArmature_mixamo.com_Layer0.004.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			auto a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200 + 1200.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_DamageArmature_mixamo.com_Layer0.006.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}

		{
			auto a = mGame->SpawnActor<Actor>();
			a->SetPosition(Vector3(450.0f, 10.0f, 50.f));
			a->SetScale(50.f);
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/jec_cube_test_003.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/jec_cube_test_003.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/jec_cube_test_003CubeRootAction.gpanim"));
		}
	}

	// Setup lights
	mGame->GetRenderer()->SetAmbientLight(Vector3(0.4f, 0.4f, 0.4f));
	DirectionalLight& dir = mGame->GetRenderer()->GetDirectionalLight();
	dir.mDirection = Vector3(0, -0.707f, -0.707f);
	dir.mDirection.Normalize();
	dir.mDiffuseColor = Vector3(0.78f, 0.88f, 1.0f);
	dir.mSpecColor = Vector3(0.2f, 0.2f, 0.2f);

	// Start music
	//mGame->GetAudioSystem()->PlayEvent("event:/Music");

	// Enable relative mouse mode for camera look
	SDL_SetRelativeMouseMode(SDL_TRUE);
	// Make an initial call to get relative to clear out
	SDL_GetRelativeMouseState(nullptr, nullptr);
}

void GameScene::UnloadData()
{
	Scene::UnloadData();

	//Meshデータ削除
	//mGame->GetRenderer()->UnloadMeshData("Assets/CatWarrior.gpmesh");
	//mGame->UnloadSkeletonData("Assets/CatWarrior.gpskel");
	//mGame->UnloadAnimationData("Assets/CatActionIdle.gpanim");
	//mGame->UnloadAnimationData("Assets/CatRunSprint.gpanim");

	mGame->GetRenderer()->UnloadMeshData("Assets/Target.gpmesh");

	//テクスチャデータデータ削除

	//Effekseer削除
	mGame->GetEffectSystem()->UnloadData("Assets/Effekseer/MagmaEffect.efk");

	//
	mGame->GetAudioSystem()->SetBusPaused("event:/Music", true);

	mGame->GetRenderer()->SetIsDepthShadow(true);
}

void GameScene::GenerateOutput()
{
	Scene::GenerateOutput();

	if (mGame->GetInputSystem()->GetActionMapingState("SceneNext") == EPressed) {
		mGame->SetScene(std::make_unique<SampleGame00Scene>(mGame));
	}
}
