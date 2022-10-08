// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Game.h"
#include "GameScene.h"
#include "TitleScene.h"
#include "Renderer.h"
#include "EffectSystem.h"
#include "AudioSystem.h"
#include "HUD.h"

#include "Actor.h"
#include "FollowActor.h"
#include "CubeActor.h"
#include "SphereActor.h"
#include "CylinderActor.h"
#include "CapsuleActor.h"
#include "PlaneActor.h"

#include "MeshComponent.h"
#include "EffectComponent.h"
#include "MoveComponent.h"
#include "SpriteComponent.h"
#include "RigitBodyComponent.h"

#include "SphereColliderComponent.h"
#include "BoxColliderComponent.h"
#include "CylinderColliderComponent.h"
#include "CapsuleColliderComponent.h"
#include "StaticPlaneColliderComponent.h"
#include "PlaneColliderComponent.h"

#include "CameraComponent.h"

#include "CharacterControllerComponent.h"
#include "PointLightComponent.h"
#include "Mesh.h"
#include "Texture.h"
#include "HUD.h"

#include "Skeleton.h"
#include "Animation.h"
#include "SkeletalMeshComponent.h"

#include "InputSystem.h"
#include "SelfKillTimerScriptComponent.h"

GameScene::GameScene(Game* game) : Scene(game)
, mFollowActor(nullptr)
{
}


void GameScene::LoadData()
{
	new HUD(mGame);

	// Load English text
	mGame->LoadText("Assets/English.gptext");

	// Create actors
	{
		// Create actors
		Actor* a = nullptr;
		Quaternion q;

		//Effekseer test
#if 1
		{
			a = new Actor(mGame);
			a->SetPosition(Vector3(200.0f, -200.0f, 0.0f));
			a->SetScale(30.f);
			Quaternion inc(Vector3::UnitX, 1.f);
			auto ec = new EffectComponent(a);
			//ec->SetEffect(mGame->GetEffectSystem()->GetEffect("Assets/Effekseer/PowerUp.efk"));
			//ec->SetEffect(mGame->GetEffectSystem()->GetEffect("Assets/Effekseer/MagicFire2.efk"));
			//ec->SetEffect(mGame->GetEffectSystem()->GetEffect("Assets/Effekseer/snowstorm.efk"));
			//ec->SetEffect(mGame->GetEffectSystem()->GetEffect("Assets/Effekseer/MagicHeal2.efk"));
			ec->SetEffect(mGame->GetEffectSystem()->GetEffect("Assets/Effekseer/MagmaEffect.efk"));
			//auto scm = new SphereColliderComponent(a, false);
			//scm->SetCollisionObject(Vector3::Zero, 120.f);

		}
#endif

		// Different camera actors
#if 1
		{
			mFollowActor = new FollowActor(mGame);
		}
#else
		{
			a = new Actor(mGame);
			a->SetPosition(Vector3(-500.0f, 0.0f, 100.0f));
			auto cm = new CameraComponent(a);
			auto camPos = a->GetPosition();
			auto camTarget = Vector3().Zero;

			Matrix4 view = Matrix4::CreateLookAt(camPos, camTarget, Vector3::UnitZ);
			cm->SetViewMatrix(view);
		}
#endif

		// Physics Test
		{
			a = new SphereActor(mGame);
			a->SetPosition(Vector3(0.0f, 10.0f, 550.0f));
			a->SetScale(100.f);
			auto scm = new SphereColliderComponent(a, false);
			scm->SetCollisionObject(Vector3::Zero, 50.f);
			scm->SetFriction(0.9f);
			auto rb = new RigidBodyComponent(a);
			rb->SetRigitBody();
		}

		{
			{
				a = new CylinderActor(mGame);
				a->SetPosition(Vector3(0.0f, -400.0f, 700.0f));
				auto scale = Vector3(100.0f, 100.0f, 100.0f);
				a->SetScale(scale);
				auto ccm = new CylinderColliderComponent(a, false);
				ccm->SetCollisionObject(Vector3::Zero, Vector3(scale.x / 2.f, scale.x, scale.z / 2.f));
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				auto rb = new RigidBodyComponent(a);
				rb->SetRigitBody();
			}
			{
				a = new CylinderActor(mGame);
				a->SetPosition(Vector3(0.0f, -400.0f, 500.0f));
				auto scale = Vector3(100.0f, 100.0f, 100.0f);
				a->SetScale(scale);
				auto ccm = new CylinderColliderComponent(a, false);
				ccm->SetCollisionObject(Vector3::Zero, Vector3(scale.x / 2.f, scale.x, scale.z / 2.f));
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				auto rb = new RigidBodyComponent(a);
				rb->SetRigitBody();
			}

			{
				a = new SphereActor(mGame);
				a->SetPosition(Vector3(0.0f, -400.0f, 200.0f));
				auto scale = 100.0f;
				a->SetScale(scale);
				auto ccm = new SphereColliderComponent(a, scale / 2.f);
				ccm->SetCollisionObject(Vector3::Zero, 50.f);
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				auto rb = new RigidBodyComponent(a);
				rb->SetRigitBody();
			}
		}
		{
			{
				auto a = new CapsuleActor(mGame);
				a->SetPosition(Vector3(0.0f, 400.0f, 600.0f));
				auto scale = Vector3(100.0f, 100.0f, 300.0f);
				a->SetScale(scale);
				auto ccm = new CapsuleColliderComponent(a, false);
				ccm->SetCollisionObject(Vector3::Zero, scale.x / 2.f, scale.z);
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				auto rb = new RigidBodyComponent(a);
				rb->SetRigitBody();
			}
			{
				a = new SphereActor(mGame);
				a->SetPosition(Vector3(0.0f, 410.0f, 200.0f));
				auto scale = 100.f;
				a->SetScale(scale);
				auto ccm = new SphereColliderComponent(a, false);
				ccm->SetCollisionObject(Vector3::Zero, scale / 2.f);
				ccm->SetFriction(1.f);
				ccm->SetRestitution(0.9f);
				auto rb = new RigidBodyComponent(a);
				rb->SetRigitBody();
			}
		}

		{
#if 1
			a = new PlaneActor(mGame);
			a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
			a->SetScale(Vector3(1.0f, 1.0f, 1.0f));
			auto ccm = new StaticPlaneColliderComponent(a, false);
			ccm->SetCollisionObject(Vector3::Zero, Vector3::UnitZ, 1);
			ccm->SetRestitution(0.75f);
#else
			a = new PlaneActor(mGame);
			a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
			a->SetScale(Vector3(1.0f, 1.0f, 1.0f));
			a->SetRotation(Quaternion(Vector3::UnitX, Math::ToRadians(20)));
			auto ccm = new PlaneColliderComponent(a, false);
			ccm->SetCollisionObject(Vector3::Zero, Vector2(2000, 2000));
#endif
		}

		//アニメーションの検証用
		{
			a = new Actor(mGame);
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(450.0f, 200.0f, 0.f));
			a->SetScale(100.f);
			auto smc = new SkeletalMeshComponent(a);
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/MobManSkin001.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/MobManSkin001.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/MobManSkin001Armature_mixamo.com_Layer0.001.gpanim"));
		}
		{
			a = new Actor(mGame);
			a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			a->SetPosition(Vector3(450.0f, 350.0f, 0.f));
			//a->SetScale(100.f);
			auto smc = new SkeletalMeshComponent(a);
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/MobManSkin001.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/MobManSkin001.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/MobManSkin002Armature_mixamo.com_Layer0.gpanim"));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			a = new Actor(mGame);
			a->SetPosition(Vector3(450.0f, 500.0f, 0.f));
			auto smc = new MeshComponent(a);
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/MobMan001.gpmesh"));
			smc->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(-90)));
			smc->SetScale(Vector3(100.f, 100.f, 100.f));
		}
		{
			a = new Actor(mGame);
			a->SetPosition(Vector3(450.0f, 10.0f, 50.f));
			a->SetScale(50.f);
			auto smc = new SkeletalMeshComponent(a);
			smc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/jec_cube_test_003.gpmesh"));
			smc->SetSkeleton(mGame->GetSkeleton("Assets/jec_cube_test_003.gpskel"));
			smc->PlayAnimation(mGame->GetAnimation("Assets/jec_cube_test_003CubeRootAction.gpanim"));
			//auto bcm = new BoxColliderComponent(a, false);
			//bcm->SetCollisionObject(Vector3::Zero, Vector3(50, 50, 50));
			//bcm->SetFriction(1.f);
			//auto rb = new RigidBodyComponent(a);
			//rb->SetRigitBody();
		}

		{
			a = new CubeActor(mGame);
			a->SetPosition(Vector3(-200.0f, 0.0f, 0.0f));
			a->SetScale(Vector3(100.f, 200.f, 200.f));
			auto bcm = new BoxColliderComponent(a, false);
			bcm->SetCollisionObject(Vector3::Zero, Vector3(50, 100, 100));
			bcm->SetRestitution(0.9f);
			auto rb = new RigidBodyComponent(a);
			rb->SetRigitBody();
		}

		{
			a = new Actor(mGame);
			a->SetPosition(Vector3(0.0f, 120.0f, -80.0f));
			a->SetRotation(Quaternion(Vector3::UnitX, Math::ToRadians(30)));
			auto mc = new MeshComponent(a);
			auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_cube_100.gpmesh");
			mc->SetMesh(mesh);
			auto bcm = new BoxColliderComponent(a, false);
			bcm->SetCollisionObject(Vector3::Zero, Vector3(50, 50, 50));
		}

		{
			a = new Actor(mGame);
			a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
			auto mc = new MeshComponent(a);
			auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_arrow_100.gpmesh");
			mc->SetMesh(mesh);
		}
	}

	// UI elements
	//mGame->GetHUD()->SetPlayer(mFollowActor);

	// Setup lights
	mGame->GetRenderer()->SetAmbientLight(Vector3(0.4f, 0.4f, 0.4f));
	DirectionalLight& dir = mGame->GetRenderer()->GetDirectionalLight();
	dir.mDirection = Vector3(0.0f, -0.707f, -0.707f);
	dir.mDiffuseColor = Vector3(0.78f, 0.88f, 1.0f);
	dir.mSpecColor = Vector3(0.8f, 0.8f, 0.8f);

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
	mGame->GetRenderer()->UnloadMeshData("Assets/Plane.gpmesh");
	mGame->GetRenderer()->UnloadMeshData("Assets/CatWarrior.gpmesh");
	mGame->GetRenderer()->UnloadMeshData("Assets/Cube.gpmesh");
	mGame->UnloadSkeletonData("Assets/CatWarrior.gpskel");
	mGame->UnloadAnimationData("Assets/CatActionIdle.gpanim");
	mGame->UnloadAnimationData("Assets/CatRunSprint.gpanim");

	mGame->GetRenderer()->UnloadMeshData("Assets/Target.gpmesh");

	//テクスチャデータデータ削除

	//Effekseer削除
	mGame->GetEffectSystem()->UnloadData("Assets/Effekseer/MagmaEffect.efk");

	//
	mGame->GetAudioSystem()->SetBusPaused("event:/Music", true);
}

void GameScene::GenerateOutput()
{
	Scene::GenerateOutput();
}

void GameScene::UpdateGame()
{
	Scene::UpdateGame();

	static int frame = 0;

	if (mGame->GetInputSystem()->GetActionMapingState("Fire") == EPressed)
	{
		auto vec= mFollowActor->GetForward();
		auto pos = mFollowActor->GetPosition();
		pos.z += 100.f;
		{
			auto a = new SphereActor(mGame);
			auto stk = new SelfKillTimerScriptComponent(a);
			a->SetPosition(pos + vec*100.f);
			a->SetScale(50.f);
			auto scm = new SphereColliderComponent(a, false);
			scm->SetCollisionObject(Vector3::Zero, 25.f);
			scm->SetFriction(0.9f);
			auto rb = new RigidBodyComponent(a);
			rb->SetRigitBody();
			rb->ApplyForce(vec * 1000000.f, Vector3::Zero);
		}

	}

	//if (frame++ >= 60 * 3) {
	//	frame = 0;
	//	mGame->SetScene(std::make_unique<TitleScene>(mGame));
	//}
}