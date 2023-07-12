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

EffectComponent::EffectComponent(Actor* owner, int updateOrder, SceneComponent* parent)
	:SceneComponent(owner, updateOrder, parent)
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
	if (mEffect>=0) {
		//左手たけど、このエンジンに合わせて回転させておく
		//エンジン：Ｘ軸が画面奥、Ｙ軸が画面右、Ｚ軸が画面上
		//Effekseer（左手に設定した状態）：Ｚ軸が画面奥、Ｘ軸が画面右、Ｙ軸が画面上
		Effekseer::Matrix43 rotMat43;
		rotMat43.RotationXYZ(Math::ToRadians(90.f), 0, Math::ToRadians(90.f));
		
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

	}
}

void EffectComponent::OnUpdateWorldTransform()
{
	if (mEffect >= 0) {
		//左でたけど、このエンジンに合わせて回転させておく
		//エンジン：Ｘ軸が画面奥、Ｙ軸が画面右、Ｚ軸が画面上
		//Effekseer（左手に設定した状態）：Ｚ軸が画面奥、Ｘ軸が画面右、Ｙ軸が画面上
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
