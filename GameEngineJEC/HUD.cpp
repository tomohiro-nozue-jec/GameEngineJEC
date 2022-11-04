// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// 
//
// Add SceneManager By Tomohiro Nozue
// ----------------------------------------------------------------

#include "HUD.h"
#include "Texture.h"
#include "Shader.h"
#include "Game.h"
#include "Renderer.h"
#include <algorithm>
#include "GBuffer.h"
#include "TargetComponent.h"

HUD::HUD(Game* game)
	:UIScreen(game)
	,mRadarRange(2000.0f)
	,mRadarRadius(92.0f)
	,mTargetEnemy(false)
	,mFollowActor(nullptr)
{
	Renderer* r = mGame->GetRenderer();
	mHealthBar = r->GetTexture("Assets/HealthBar.png");
	mRadar = r->GetTexture("Assets/Radar.png");
	mCrosshair = r->GetTexture("Assets/Crosshair.png");
	mCrosshairEnemy = r->GetTexture("Assets/CrosshairRed.png");
	mBlipTex = r->GetTexture("Assets/Blip.png");
	mRadarArrow = r->GetTexture("Assets/RadarArrow.png");

	mGame->SetHUD(this);
}

HUD::~HUD()
{
}

void HUD::Update(float deltaTime)
{
	UIScreen::Update(deltaTime);
}

void HUD::Draw(Shader* shader)
{
	// Crosshair
	//Texture* cross = mTargetEnemy ? mCrosshairEnemy : mCrosshair;
	//DrawTexture(shader, cross, Vector2::Zero, 2.0f);
	
	// Radar
	const Vector2 cRadarPos(-390.0f, 275.0f);
	DrawTexture(shader, mRadar, cRadarPos, 1.0f);
	// Blips
	for (Vector2& blip : mBlips)
	{
		DrawTexture(shader, mBlipTex, cRadarPos + blip, 1.0f);
	}
	// Radar arrow
	DrawTexture(shader, mRadarArrow, cRadarPos);
	
	//// Health bar
	//DrawTexture(shader, mHealthBar, Vector2(-350.0f, -350.0f));
	// Draw the mirror (bottom left)
    //Texture* mirror = mGame->GetRenderer()->GetMirrorTexture();
    //DrawTexture(shader, mirror, Vector2(-400.0f, -250.0f), 1.0f, true);

	{
		auto* tex = mGame->GetRenderer()->GetGBuffer()->GetTexture(GBuffer::EDiffuse);
		DrawTexture(shader, tex, Vector2(-400, 300.0f), 0.20f, true);

		tex = mGame->GetRenderer()->GetGBuffer()->GetTexture(GBuffer::ENormal);
		DrawTexture(shader, tex, Vector2(-400, 150.0f), 0.20f, true);

		tex = mGame->GetRenderer()->GetGBuffer()->GetTexture(GBuffer::EWorldPos);
		DrawTexture(shader, tex, Vector2(-400, 000.0f), 0.20f, true);

		tex = mGame->GetRenderer()->GetDepthShadowTexture();
		DrawTexture(shader, tex, Vector2(-400.0f, -250.0f), 0.125f, true);

		tex = mGame->GetRenderer()->GetDepthShadowTexture2();
		DrawTexture(shader, tex, Vector2(-100.0f, -250.0f), 0.125f, true);
	}

}

void HUD::AddTargetComponent(TargetComponent* tc)
{
	mTargetComps.emplace_back(tc);
}

void HUD::RemoveTargetComponent(TargetComponent* tc)
{
	auto iter = std::find(mTargetComps.begin(), mTargetComps.end(),
		tc);
	mTargetComps.erase(iter);
}
