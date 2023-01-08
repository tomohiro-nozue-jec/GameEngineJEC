// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "ColliderComponent.h"
#include "JecMath.h"

class CharacterControllerComponent : public ColliderComponent
{
public:
	CharacterControllerComponent(class Actor* owner, bool isTrigger=false);
	~CharacterControllerComponent();

	//とりあえず仮実装なので、mpCharacterControllerをかえすが、いずれは直接アクセスすず、関数経由にする予定。
	class btKinematicCharacterController* GetBtCharacterController() { return(mpCharacterController); }

	void InitCollisionObject(const Vector3& center, float radius, float height, float stepHeight= 0.5, float slopeRadians= Math::ToRadians(45.0)) override;

	void Update(float deltaTime) override;

	void SetWalkDirection(const Vector3& walkDirection);
	void SetAngularVelocity(const Vector3& velocity);
	bool OnGround() const;
	void ApplyImpulse(const Vector3& v);

protected:
	class btKinematicCharacterController* mpCharacterController;
};
