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
		mpCharMoveCom->InitCollisionObject(stepHeight, slopeRadians);
	}
	void SetWalkDirection(const Vector3& walkDirection) { mpCharMoveCom->SetWalkDirection(walkDirection);}
	void SetAngularVelocity(const Vector3& velocity) { mpCharMoveCom->SetAngularVelocity(velocity); }
	void SetFallSpeed(float fallSpeed) { mpCharMoveCom->SetFallSpeed(fallSpeed); }
	void SetRestitution(float rest) { mpCharMoveCom->SetRestitution(rest); }
	void SetGravity(const Vector3& gravity) { mpCharMoveCom->SetGravity(gravity); }
	bool OnGround() const { return mpCharMoveCom->OnGround(); }
	void ApplyImpulse(const Vector3& v) { mpCharMoveCom->ApplyImpulse(v); }
	const Vector3 GetLinearVelocity() const { return mpCharMoveCom->GetLinearVelocity(); }

	class ControllerActor* GetController() { return mpControllerActor; }

private:
	class CharacterMoveComponentEx* mpCharMoveCom;
	class ControllerActor* mpControllerActor;

protected:
};
