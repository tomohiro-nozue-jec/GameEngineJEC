// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2021 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "EffectComponent.h"
#include "Actor.h"
#include "Game.h"
#include "EffectSystem.h"
#include <Effekseer.h>

EffectComponent::EffectComponent(Actor* owner, SceneComponent* parent)
	:SceneComponent(owner, parent)
	,mEffect(-1)
{
	mOwner->GetGame()->GetEffectSystem()->AddEffectComp(this);
}

EffectComponent::~EffectComponent()
{
	mOwner->GetGame()->GetEffectSystem()->RemoveEffectComp(this);
}

void EffectComponent::Update(float deltaTime)
{
	Component::Update(deltaTime);

	if (mEffect>=0) {
		//¶Žè‚½‚¯‚ÇA‚±‚ÌƒGƒ“ƒWƒ“‚É‡‚í‚¹‚Ä‰ñ“]‚³‚¹‚Ä‚¨‚­
		//ƒGƒ“ƒWƒ“F‚wŽ²‚ª‰æ–Ê‰œA‚xŽ²‚ª‰æ–Ê‰EA‚yŽ²‚ª‰æ–Êã
		//Effekseeri¶Žè‚ÉÝ’è‚µ‚½ó‘ÔjF‚yŽ²‚ª‰æ–Ê‰œA‚wŽ²‚ª‰æ–Ê‰EA‚xŽ²‚ª‰æ–Êã
		Effekseer::Matrix43 rotMat43;
		rotMat43.RotationXYZ(Math::ToRadians(90.f), 0, Math::ToRadians(90.f));

#if 0
		// Set the world transform
		auto worldMat=  mOwner->GetWorldTransform();
		Effekseer::Matrix43 worldMat43;
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 3; j++) {
				worldMat43.Value[i][j] = worldMat.mat[i][j];
			}
		}
		Effekseer::Matrix43::Multiple(worldMat43, rotMat43, worldMat43);
		mOwner->GetGame()->GetEffectSystem()->SetEffectMatrix(mEffect, worldMat43);
#else
		
		// Set the world transform
		auto worldMat = mOwner->GetWorldTransform();
		Effekseer::Matrix43 worldMat43;
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 3; j++) {
				worldMat43.Value[i][j] = mWorldTransform.mat[i][j];
			}
		}
		Effekseer::Matrix43::Multiple(worldMat43, rotMat43, worldMat43);
		mOwner->GetGame()->GetEffectSystem()->SetEffectMatrix(mEffect, worldMat43);
#endif

	}
}

void EffectComponent::OnUpdateWorldTransform()
{
	if (mEffect >= 0) {
		//¶‚Å‚½‚¯‚ÇA‚±‚ÌƒGƒ“ƒWƒ“‚É‡‚í‚¹‚Ä‰ñ“]‚³‚¹‚Ä‚¨‚­
		//ƒGƒ“ƒWƒ“F‚wŽ²‚ª‰æ–Ê‰œA‚xŽ²‚ª‰æ–Ê‰EA‚yŽ²‚ª‰æ–Êã
		//Effekseeri¶Žè‚ÉÝ’è‚µ‚½ó‘ÔjF‚yŽ²‚ª‰æ–Ê‰œA‚wŽ²‚ª‰æ–Ê‰EA‚xŽ²‚ª‰æ–Êã
		Effekseer::Matrix43 rotMat43;
		rotMat43.RotationXYZ(Math::ToRadians(90.f), 0, Math::ToRadians(90.f));

		// Set the world transform
#if 0
		auto worldMat = mOwner->GetWorldTransform();
		Effekseer::Matrix43 worldMat43;
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 3; j++) {
				worldMat43.Value[i][j] = worldMat.mat[i][j];
			}
		}
		Effekseer::Matrix43::Multiple(worldMat43, rotMat43, worldMat43);
		mOwner->GetGame()->GetEffectSystem()->SetEffectMatrix(mEffect, worldMat43);
#else
		Effekseer::Matrix43 worldMat43;
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 3; j++) {
				worldMat43.Value[i][j] = mWorldTransform.mat[i][j];
			}
		}
		Effekseer::Matrix43::Multiple(worldMat43, rotMat43, worldMat43);
		mOwner->GetGame()->GetEffectSystem()->SetEffectMatrix(mEffect, worldMat43);
#endif

	}
}
