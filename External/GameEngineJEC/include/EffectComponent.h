// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2021 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "SceneComponent.h"
#include <Effekseer.h>

class EffectComponent : public SceneComponent
{
public:
	EffectComponent(class Actor* owner, int updateOrder = 100, SceneComponent* parent = nullptr);
	~EffectComponent();

	void Update(float deltaTime) override;
	void OnUpdateWorldTransform() override;

	// Set the effect index used by mesh component
	virtual void SetEffect(Effekseer::Handle effect) { 
		mEffect = effect;
	}
	Effekseer::Handle GetEffect() { return mEffect; }
protected:
	Effekseer::Handle mEffect;
};
