// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "GameEngineJEC.h"

#include "TitleScene.h"
#include "GameScene.h"
#include "SampleGame00Scene.h"

TitleScene::TitleScene(Game* game) : Scene(game)
{
}

void TitleScene::LoadData()
{
	// Load English text
	mGame->LoadText("Assets/English.gptext");

	mGame->GetRenderer()->SetIsDepthShadow(false);

	Actor* a = nullptr;
	{
		a = mGame->SpawnActor<Actor>();
		auto mc = a->CreateComponent<SpriteComponent>();
		auto img = mGame->GetRenderer()->GetTexture("Assets/Title.png");
		mc->SetTexture(img);

		a->SetScale(0.5);
		a->SetPosition(Vector3(100.f, 300, 0));
		a->SetRotation(Quaternion(Vector3::UnitZ, Math::ToRadians(10)));
	}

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

	if (mGame->GetInputSystem()->GetActionMapingState("SceneNext") == EPressed) {
		mGame->SetScene(std::make_unique<GameScene>(mGame));
	}
}