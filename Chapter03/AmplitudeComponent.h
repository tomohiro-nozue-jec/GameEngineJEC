// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"

class AmplitudeComponent : public Component
{
public:
	// Lower update order to update first
	AmplitudeComponent(class Actor* owner, int updateOrder = 10);

	void Update(float deltaTime) override;

	void SetFrequency(float frequency) { mFrequency = frequency; }
	void SetAmpitude(const Vector3 &ampitude) { mAmpitude = ampitude; }

protected:
	Quaternion	mRot;
	Vector3		mPos;
	float		mTimer;

	float		mFrequency;	//U“®”i‚P•bŠÔ‚É‰•œ‚·‚é‰ñ”j
	Vector3		mAmpitude;	//U•
};
