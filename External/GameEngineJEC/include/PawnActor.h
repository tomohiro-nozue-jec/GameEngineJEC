#pragma once

#include "Actor.h"
#include "CharacterMoveComponentEx.h"


class PawnActor : public Actor
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	PawnActor(class Game* game, Actor* parent = nullptr);

	/**
	* デストラクタ
	*
	*/
	~PawnActor();

	void SetController(class ControllerActor * pController) { mpControllerActor = pController; }

	void InitCollisionObject(float stepHeight = 0.5, float slopeRadians = Math::ToRadians(45.0))
	{
		mpCharMoveComp->InitCollisionObject(stepHeight, slopeRadians);
	}
	void SetWalkDirection(const Vector3& walkDirection) { mpCharMoveComp->SetWalkDirection(walkDirection);}
	void SetAngularVelocity(const Vector3& velocity) { mpCharMoveComp->SetAngularVelocity(velocity); }
	void SetFallSpeed(float fallSpeed) { mpCharMoveComp->SetFallSpeed(fallSpeed); }
	void SetRestitution(float rest) { mpCharMoveComp->SetRestitution(rest); }
	void SetGravity(const Vector3& gravity) { mpCharMoveComp->SetGravity(gravity); }
	bool OnGround() const { return mpCharMoveComp->OnGround(); }
	void ApplyImpulse(const Vector3& v) { mpCharMoveComp->ApplyImpulse(v); }
	const Vector3 GetLinearVelocity() const { return mpCharMoveComp->GetLinearVelocity(); }

	class ControllerActor* GetController() { return mpControllerActor; }

	void AddMovementInput(const Vector3 &moveInput);

private:
	class ControllerActor* mpControllerActor;
protected:
	class CharacterMoveComponentEx* mpCharMoveComp;
};
