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

class CharacterMoveComponentEx : public Component
{
public:
	CharacterMoveComponentEx(class Actor* owner, int updateOrder = 100);
	~CharacterMoveComponentEx();

	void Start() override;
	void Update(float deltaTime) override;
	void UpdateAfter(float deltaTime) override;

	void SetWalkDirection(const Vector3& walkDirection);
	void SetAngularVelocity(const Vector3& velocity);
	void SetFallSpeed(float fallSpeed);
	void SetRestitution(float rest);
	void SetGravity(const Vector3& gravity);
	void ReloadTranslate();
	bool OnGround() const;
	void ApplyImpulse(const Vector3& v);
	const Vector3 GetLinearVelocity() const;

	void AddInputVector(const Vector3& inputVector);
	const Vector3 GetInputVector() const { return inputVector; }

	void InitCollisionObject(float stepHeight = 0.5, float slopeRadians = Math::ToRadians(45.0));

protected:
	class btKinematicCharacterController* mpCharacterController;
	class ColliderComponent* mpColliderComponent;

	float mStepHeight;
	float mSlopeRadians;

	Vector3 inputVector;
};
