
// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Game.h"
#include "SampleGame00Scene.h"
#include "GameScene.h"

#include "Renderer.h"

#include "Actor.h"
#include "CubeActor.h"
#include "SphereActor.h"
#include "BarActor.h"

#include "MeshComponent.h"
#include "SpriteComponent.h"
#include "CameraComponent.h"
#include "PointLightComponent.h"
#include "BoxColliderComponent.h"
#include "SphereColliderComponent.h"
#include "RigitBodyComponent.h"
#include "MoveComponent.h"
#include "BlockScriptComponent.h"

#include "Mesh.h"
#include "Texture.h"

#include "btBulletDynamicsCommon.h"



SampleGame00Scene::SampleGame00Scene(Game* game) : Scene(game)
{
}


void SampleGame00Scene::LoadData()
{
	// Load English text
	mGame->LoadText("Assets/English.gptext");

	//Arrow
	{
		auto a = new Actor(mGame);
		a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		auto mc = new MeshComponent(a);
		auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_arrow_100.gpmesh");
		mc->SetMesh(mesh);
	}

	//Camera
	{
		auto a = new Actor(mGame);
		a->SetPosition(Vector3(-600.0f, 00.0f, 250.0f));
		auto cm = new CameraComponent(a);
		auto camPos = a->GetPosition();
		auto camTarget = Vector3(0, 0, 200);

		Matrix4 view = Matrix4::CreateLookAt(camPos, camTarget, Vector3::UnitZ);
		cm->SetViewMatrix(view);
	}

	// Setup lights
	{
		mGame->GetRenderer()->SetAmbientLight(Vector3(0.4f, 0.4f, 0.4f));
		DirectionalLight& dir = mGame->GetRenderer()->GetDirectionalLight();
		dir.mDirection = Vector3(0.0f, -0.707f, -0.707f);
		dir.mDiffuseColor = Vector3(0.78f, 0.88f, 1.0f);
		dir.mSpecColor = Vector3(0.8f, 0.8f, 0.8f);
	}


	//Wall
	{
		//Left
		auto a = new CubeActor(mGame);
		a->SetPosition(Vector3(0.f, -150.f, 200.f));
		a->SetScale(Vector3(20.f, 20.f, 400.f));
		auto bcm = new BoxColliderComponent(a, false);
		bcm->SetCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
		bcm->SetFriction(0.f);
		bcm->SetRestitution(1.f);

		//Right
		a = new CubeActor(mGame);
		a->SetPosition(Vector3(0.f, 150.f, 200.f));
		a->SetScale(Vector3(20.f, 20.f, 400.f));
		bcm = new BoxColliderComponent(a, false);
		bcm->SetCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
		bcm->SetFriction(0.f);
		bcm->SetRestitution(1.f);

		//Bottom
#if 0
		a = new CubeActor(mGame);
		a->SetPosition(Vector3(0.f, 0.f, 0.f));
		a->SetScale(Vector3(20.f, 300.f, 20.f));
		bcm = new BoxColliderComponent(a, false);
		bcm->SetCollisionObject(Vector3::Zero, Vector3(10.f, 150.f, 10.f));
		//bcm->SetCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
		bcm->SetFriction(0.f);
		bcm->SetRestitution(1.f);
#endif

		//Top
		a = new CubeActor(mGame);
		a->SetPosition(Vector3(0.f, 0.f, 400.f));
		a->SetScale(Vector3(20.f, 300.f, 20.f));
		bcm = new BoxColliderComponent(a, false);
		bcm->SetCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
		bcm->SetFriction(0.f);
		bcm->SetRestitution(1.f);
	}

	//Player
	{
#if 0
		//Top
		auto a = new CubeActor(mGame);
		a->SetPosition(Vector3(0.f, 0.f, 60.f));
		a->SetScale(Vector3(20.f, 100.f, 20.f));
		auto mv = new MoveComponent(a);
		mv->SetStrafeSpeed(5.f);
		auto bcm = new BoxColliderComponent(a, false);
		bcm->SetCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
		bcm->SetFriction(0.f);
		bcm->SetRestitution(1.f);
#else
		auto a = new BarActor(mGame);
#endif
}

	//Ball
	{
#if 1
		auto a = new SphereActor(mGame);
		a->SetPosition(Vector3(0.f, 50.f, 300.f));
		a->SetScale(Vector3(10.f, 10.f, 10.f));
		auto bcm = new SphereColliderComponent(a, false);
		bcm->SetCollisionObject(Vector3::Zero, 5.f);
		bcm->SetFriction(0.2f);
		bcm->SetRestitution(1.f);
		auto rb = new RigidBodyComponent(a);
		rb->SetRigitBody();
		rb->SetLinearFactor(Vector3(0.f, 1.f, 1.f));
		rb->SetGravity(Vector3(0, 0.f, 0.f));
		rb->ApplyForce(Vector3(0.f, 100000.f, 60000.f), Vector3::Zero);
#else
		for (int i = 0; i < 15; i++) {
			auto a = new SphereActor(mGame);
			a->SetPosition(Vector3(0.f, i * 20.f - 130.f, 300.f));
			a->SetScale(Vector3(10.f, 10.f, 10.f));
			auto bcm = new SphereColliderComponent(a, false);
			bcm->SetCollisionObject(Vector3::Zero, 5.f);
			bcm->SetFriction(i * 0.01f);
			bcm->SetRestitution(1.f);
			auto rb = new RigidBodyComponent(a);
			rb->SetRigitBody();
			rb->SetLinearFactor(Vector3(0.f, 1.f, 1.f));
			if (i % 4 == 0) {
				rb->SetGravity(Vector3(0, -980.f, 0.f));
				rb->ApplyForce(Vector3(0.f, 200000.f, 120000.f), Vector3::Zero);
			}
			else if (i % 4 == 1) {
				rb->SetGravity(Vector3(0, 980.f, 0.f));
				rb->ApplyForce(Vector3(0.f, -200000.f, 120000.f), Vector3::Zero);
			}
			else if (i % 4 == 2) {
				rb->SetGravity(Vector3(0, 0.f, 980.f));
				rb->ApplyForce(Vector3(0.f, 200000.f, -120000.f), Vector3::Zero);
			}
			else {
				rb->ApplyForce(Vector3(0.f, -200000.f, -120000.f), Vector3::Zero);
			}

		}
#endif
	}

	//Block
#if 1
	{
		int numY = 7;
		int numZ = 10;
		for (int z = 0; z < numZ; z++) {
			for (int y = 0; y < numY; y++) {
				auto a = new CubeActor(mGame);
				a->SetPosition(Vector3(0.f, 40.f * (y - numY / 2), z * 20.f + 100.f));
				a->SetScale(Vector3(15.f, 35.f, 15.f));
				auto bcm = new BoxColliderComponent(a, false);
				bcm->SetCollisionObject(Vector3::Zero, a->GetScale() * 0.5f);
				bcm->SetFriction(0.f);
				bcm->SetRestitution(1.0f);
				auto bscm = new BlockScriptComponent(a);
			}
		}
	}
#endif

}

void SampleGame00Scene::UnloadData()
{
	Scene::UnloadData();

}

void SampleGame00Scene::GenerateOutput()
{
	Scene::GenerateOutput();

	static int frame = 0;
	if (frame++ >= 60 * 3) {
		frame = 0;
		mGame->SetScene(std::make_unique<GameScene>(mGame));
	}
}