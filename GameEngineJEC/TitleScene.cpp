
// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Game.h"
#include "TitleScene.h"
#include "GameScene.h"
#include "SampleGame00Scene.h"
#include "Renderer.h"
#include "EffectSystem.h"
#include "HUD.h"
#include "Actor.h"
#include "PlaneActor.h"
#include "FollowActor.h"
#include "TargetActor.h"
#include "MeshComponent.h"
#include "SpriteComponent.h"
#include "PointLightComponent.h"
#include "Mesh.h"
#include "Texture.h"
#include "HUD.h"

TitleScene::TitleScene(Game* game) : Scene(game)
{
}


void TitleScene::LoadData()
{
	// Load English text
	mGame->LoadText("Assets/English.gptext");

	Actor* a = nullptr;
	{
		a = new Actor(mGame);
		auto mc = new SpriteComponent(a);
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		mc->SetTexture(img);
	}
	a->SetScale(0.5);
	a->SetPosition(Vector3(100.f, 300, 0));
	a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(10)));

	mGame->GetRenderer()->GetMesh("Assets/MobManSkin001.gpmesh");
	mGame->GetSkeleton("Assets/MobManSkin001.gpskel");
	mGame->GetAnimation("Assets/MobManSkin001Armature_mixamo.com_Layer0.001.gpanim");
	mGame->GetAnimation("Assets/MobManSkin002Armature_mixamo.com_Layer0.gpanim");
}

void TitleScene::UnloadData()
{
	Scene::UnloadData();
}

void TitleScene::GenerateOutput()
{
	Scene::GenerateOutput();

	static int frame = 0;
	if (frame++ >= 60 * 3) {
		frame = 0;
		mGame->SetScene(std::make_unique<SampleGame00Scene>(mGame));
		//mGame->SetScene(std::make_unique<GameScene>(mGame));
	}
}