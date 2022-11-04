// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "GameEngineJec.h"
#include "AmplitudeComponent.h"

AmplitudeComponent::AmplitudeComponent(class Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
	, mFrequency(1)
	, mAmpitude(Vector3(0, 100, 0))
	, mTimer(0.f)
{
	mPos = mOwner->GetPosition();
}

void AmplitudeComponent::Update(float deltaTime)
{
	Component::Update(deltaTime);

	auto qt= mOwner->GetRotation();	
	auto ampitude= Vector3::Transform(mAmpitude, qt);

	auto pos = mPos + ampitude * Math::Sin(Math::ToRadians(mTimer * (360.f * mFrequency)));
	mOwner->SetPosition(pos);

	mTimer += deltaTime;
}
