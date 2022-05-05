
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
	Actor* a = nullptr;
	{
		a = new Actor(mGame);
		a->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
		a->SetScale(10.f);
		auto mc = new MeshComponent(a);
		auto mesh = mGame->GetRenderer()->GetMesh("Assets/xyz_arrow_100.gpmesh");
		mc->SetMesh(mesh);
	}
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
		mGame->SetScene(std::make_unique<GameScene>(mGame));
	}
}