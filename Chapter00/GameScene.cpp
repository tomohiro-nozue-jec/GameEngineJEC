#include "GameEngineJEC.h"

#include "GameScene.h"
#include "TitleScene.h"
#include "SampleGame00Scene.h"
#include "PlayerActor.h"
#include "PlayerComponent.h"

GameScene::GameScene(Game* game) : Scene(game)
{
}


void GameScene::LoadData()
{
	new HUD(mGame);

	// Load English text
	mGame->LoadText("Assets/English.gptext");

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
			//auto scm = CreateComponent<SphereColliderComponent>();
			//scm->SetCollisionObject(Vector3::Zero, 120.f);
		}
#endif

		// Different camera actors
		{
			auto a= mGame->SpawnActor<PlayerActor>();
			a->CreateComponent<PlayerComponent>();
		}

		// Physics Test
		{
			a = mGame->SpawnActor<SphereActor>();
			a->SetPosition(Vector3(0.0f, 10.0f, 550.0f));
			a->SetScale(100.f);
			auto scm = a->CreateComponent<SphereColliderComponent>();
			scm->InitCollisionObject(Vector3::Zero, 50.f);
			scm->SetFriction(0.9f);
			auto rb = a->CreateComponent<RigidBodyComponent>();
		}

		{
			{
				a = mGame->SpawnActor<CylinderActor>();
				a->SetPosition(Vector3(0.0f, -400.0f, 700.0f));
				auto scale = Vector3(100.0f, 100.0f, 300.0f);
				a->SetScale(scale);
				auto ccm = a->CreateComponent<CylinderColliderComponent>();
				ccm->InitCollisionObject(Vector3::Zero, Vector3(scale.x / 2.f, scale.x / 2.f, scale.z/2.f));
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				auto rb = a->CreateComponent<RigidBodyComponent>();
			}
			{
				a = mGame->SpawnActor<CylinderActor>();
				a->SetPosition(Vector3(0.0f, -400.0f, 500.0f));
				auto scale = Vector3(20.0f, 20.0f, 100.0f);
				a->SetScale(scale);
				auto ccm = a->CreateComponent<CylinderColliderComponent>();
				ccm->InitCollisionObject(Vector3::Zero, Vector3(scale.x / 2.f, scale.x / 2.f, scale.z / 2.f));
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				auto rb = a->CreateComponent<RigidBodyComponent>();
			}

			{
				a = mGame->SpawnActor<SphereActor>();
				a->SetPosition(Vector3(0.0f, -400.0f, 200.0f));
				auto scale = 100.0f;
				a->SetScale(scale);
				auto ccm = a->CreateComponent<SphereColliderComponent>();
				ccm->InitCollisionObject(Vector3::Zero, 50.f);
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				auto rb = a->CreateComponent<RigidBodyComponent>();
			}
		}
		{
			{
				auto a = mGame->SpawnActor<CapsuleActor>();
				a->SetPosition(Vector3(0.0f, 400.0f, 600.0f));
				auto scale = Vector3(100.0f, 100.0f, 300.0f);
				a->SetScale(scale);
				auto ccm = a->CreateComponent<CapsuleColliderComponent>();
				ccm->InitCollisionObject(Vector3::Zero, scale.x / 2.f, scale.z);
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				auto rb = a->CreateComponent<RigidBodyComponent>();
			}
			{
				a = mGame->SpawnActor<SphereActor>();
				a->SetPosition(Vector3(0.0f, 410.0f, 200.0f));
				auto scale = 100.f;
				a->SetScale(scale);
				auto ccm = a->CreateComponent<SphereColliderComponent>();
				ccm->InitCollisionObject(Vector3::Zero, scale / 2.f);
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				auto rb = a->CreateComponent<RigidBodyComponent>();
			}
		}

		{
#if 1
			a = mGame->SpawnActor<PlaneActor>();
			a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
			a->SetScale(Vector3(100000.0f, 100000.0f, 1.f));
			auto ccm = a->CreateComponent<StaticPlaneColliderComponent>();
			ccm->InitCollisionObject(Vector3::Zero, Vector3::UnitZ, 1);
			ccm->SetRestitution(0.75f);
#else
			a = mGame->SpawnActor<PlaneActor>();
			a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
			a->SetScale(Vector3(1.0f, 1.0f, 1.0f));
			a->SetRotation(Quaternion(Vector3::UnitX, Math::ToRadians(20)));
			auto ccm = a->CreateComponent<PlaneColliderComponent>();
			ccm->SetCollisionObject(Vector3::Zero, Vector2(2000, 2000));
#endif
		}

		//アニメーションの検証用
		{
			a = mGame->SpawnActor<Actor>();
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
			a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200+300.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_KickArmature_mixamo.com_Layer0.008.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200 + 450.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_PunchArmature_mixamo.com_Layer0.007.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200 + 600.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_KneelingDownArmature_mixamo.com_Layer0.005.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200 + 750.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_runArmature_mixamo.com_Layer0.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200 + 900.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_WalkArmature_mixamo.com_Layer0.009.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200 + 1050.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_FallDownArmature_mixamo.com_Layer0.004.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			a = mGame->SpawnActor<Actor>();
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(380.0f, 200 + 1200.0f, 0.f));
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/ch_w001_ver04.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/ch_w001_ver04.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/ch_w001_ver04_DamageArmature_mixamo.com_Layer0.006.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}

		{
			a = mGame->SpawnActor<Actor>();
			a->SetPosition(Vector3(450.0f, 10.0f, 50.f));
			a->SetScale(50.f);
			auto smc = a->CreateComponent<SkeletalMeshComponent>();
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/jec_cube_test_003.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/jec_cube_test_003.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/jec_cube_test_003CubeRootAction.gpanim"));
			//auto bcm = a->CreateComponent<BoxColliderComponent>();
			//bcm->SetCollisionObject(Vector3::Zero, Vector3(50, 50, 50));
			//bcm->SetFriction(1.f);
			//auto rb = a->CreateComponent<RigidBodyComponent>();
			//rb->SetRigitBody();
		}

		{
			//a = mGame->SpawnActor<CubeActor>();
			//a->SetPosition(Vector3(-200.0f, 0.0f, 0.0f));
			//a->SetScale(Vector3(100.f, 200.f, 200.f));
			//auto bcm = a->CreateComponent<BoxColliderComponent>();
			//bcm->SetCollisionObject(Vector3::Zero, Vector3(50, 100, 100));
			//bcm->SetRestitution(0.9f);
			//auto rb = a->CreateComponent<RigidBodyComponent>();
			//rb->SetRigitBody();
		}

		{
			//a = mGame->SpawnActor<Actor>();
			//a->SetPosition(Vector3(0.0f, 120.0f, -80.0f));
			//a->SetRotation(Quaternion(Vector3::UnitX, Math::ToRadians(30)));
			//auto mc = a->CreateComponent<MeshComponent>();
			//auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_cube_100.gpmesh");
			//mc->SetMesh(mesh);
			//auto bcm = a->CreateComponent<BoxColliderComponent>();
			//bcm->SetCollisionObject(Vector3::Zero, Vector3(50, 50, 50));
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