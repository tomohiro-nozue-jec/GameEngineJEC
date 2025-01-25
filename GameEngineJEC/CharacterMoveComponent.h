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

class CharacterMoveComponent : public ColliderComponent
{
public:
	CharacterMoveComponent(class Actor* owner, int updateOrder = 100);
	~CharacterMoveComponent();

	void InitCollisionObject(const Vector3& center, float radius, float height, float stepHeight = 0.5, float slopeRadians = Math::ToRadians(45.0));
	void InitCollisionObject(const Vector3& center, const Vector3& size, float stepHeight = 0.5, float slopeRadians = Math::ToRadians(45.0));

	void Update(float deltaTime) override;

	void SetWalkDirection(const Vector3& walkDirection);
	void SetAngularVelocity(const Vector3& velocity);
	void SetFallSpeed(float fallSpeed);
	void SetRestitution(float rest);
	void SetGravity(const Vector3& gravity);
	void ReloadTranslate();
	bool OnGround() const;
	void ApplyImpulse(const Vector3& v);
	const Vector3 GetLinearVelocity() const;

protected:
	class btKinematicCharacterController* mpCharacterController;
};
