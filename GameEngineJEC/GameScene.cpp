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
#include "MeshComponent.h"
#include "EffectComponent.h"
#include "MoveComponent.h"
#include "SpriteComponent.h"
#include "RigitBodyComponent.h"
#include "SphereColliderComponent.h"
#include "BoxColliderComponent.h"
#include "StaticPlaneColliderComponent.h"
#include "CharacterControllerComponent.h"
#include "PointLightComponent.h"
#include "Mesh.h"
#include "Texture.h"
#include "HUD.h"

GameScene::GameScene(Game* game) : Scene(game)
	, mFollowActor( nullptr)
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
			a->SetPosition(Vector3(0.0f, 10.0f, 0.0f));
			a->SetScale(10.f);
			Quaternion inc(Vector3::UnitX, 1.f);
			auto ec = new EffectComponent(a);
			//ec->SetEffect(mGame->GetEffectSystem()->GetEffect("Assets/Effekseer/PowerUp.efk"));
			//ec->SetEffect(mGame->GetEffectSystem()->GetEffect("Assets/Effekseer/MagicFire2.efk"));
			//ec->SetEffect(mGame->GetEffectSystem()->GetEffect("Assets/Effekseer/snowstorm.efk"));
			//ec->SetEffect(mGame->GetEffectSystem()->GetEffect("Assets/Effekseer/MagicHeal2.efk"));
			ec->SetEffect(mGame->GetEffectSystem()->GetEffect("Assets/Effekseer/MagmaEffect.efk"));
		}
#endif

		// Different camera actors
		{
			mFollowActor = new FollowActor(mGame);
		}

		// Physics Test
#if 1
		{
			a = new Actor(mGame);
			a->SetPosition(Vector3(0.0f, 10.0f, 550.0f));
			auto mc = new MeshComponent(a);
			auto mesh= mGame->GetRenderer()->GetMesh("Assets/Sphere.gpmesh");
			mc->SetMesh(mesh);

			auto scm = new SphereColliderComponent(a, false);
			scm->SetCollisionObject(Vector3::Zero, 12.5);
			scm->SetFriction(1.f);
			auto rb = new RigidBodyComponent(a);
			rb->SetRigitBody();
		}

		{
			a = new Actor(mGame);
			a->SetPosition(Vector3(0.0f, 10.0f, 450.0f));
			auto mc = new MeshComponent(a);
			auto mesh = mGame->GetRenderer()->GetMesh("Assets/Cube02.gpmesh");
			mc->SetMesh(mesh);

			auto bcm = new BoxColliderComponent(a, false);
			bcm->SetCollisionObject(Vector3::Zero, Vector3(50, 50, 50));
			bcm->SetFriction(1.f);
			auto rb = new RigidBodyComponent(a);
			rb->SetRigitBody();
		}

		//{
		//	a = new Actor(mGame);
		//	a->SetPosition(Vector3(0.0f, 0.0, 140.0f));
		//	auto mc = new MeshComponent(a);
		//	auto mesh = mGame->GetRenderer()->GetMesh("Assets/Cube02.gpmesh");
		//	mc->SetMesh(mesh);
		//	auto ccc = new CharacterControllerComponent(a, false);
		//	ccc->SetCollisionObject(Vector3::Zero, 50, 1);
		//}

		//{
		//	a = new Actor(mGame);
		//	auto mc = new MeshComponent(a);
		//	auto mesh = mGame->GetRenderer()->GetMesh("Assets/Cube02.gpmesh");
		//	mc->SetMesh(mesh);
		//	auto bcm = new BoxColliderComponent(a, false);
		//	bcm->SetCollisionObject(Vector3::Zero, Vector3(50, 50, 50));
		//}

		{
			a = new Actor(mGame);
			a->SetPosition(Vector3(0.0f, 120.0f, -80.0f));
			a->SetRotation(Quaternion(Vector3::UnitX, Math::ToRadians(30)));
			auto mc = new MeshComponent(a);
			auto mesh = mGame->GetRenderer()->GetMesh("Assets/Cube02.gpmesh");
			mc->SetMesh(mesh);
			auto bcm = new BoxColliderComponent(a, false);
			bcm->SetCollisionObject(Vector3::Zero, Vector3(50, 50, 50));
		}

		{
			a = new Actor(mGame);
			a->SetPosition(Vector3(0.0f, 0, 0.f));
			auto bcm = new StaticPlaneColliderComponent(a, false);
			bcm->SetCollisionObject(Vector3::Zero, Vector3::UnitZ, 1);
		}
#endif
		{
			a = new Actor(mGame);
			a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
			auto mc = new MeshComponent(a);
			auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_arrow_100.gpmesh");
			mc->SetMesh(mesh);
		}

		//{
		//	a = new Actor(mGame);
		//	a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		//	auto mc = new MeshComponent(a);
		//	auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_arrow_test.gpmesh");
		//	mc->SetMesh(mesh);
		//}
	}

	// UI elements
	mGame->GetHUD()->SetPlayer(mFollowActor);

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
	mGame->GetAudioSystem()->SetBusPaused("event:/Music",true);
}

void GameScene::GenerateOutput()
{
	Scene::GenerateOutput();

	static int frame = 0;
	//if (frame++ >= 60 * 10) {
	//	frame = 0;
	//	mGame->SetScene(std::make_unique<TitleScene>(mGame));
	//}
}