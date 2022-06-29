// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"
#include "Math.h"
#include <map>

class ColliderComponent : public Component
{
public:
	ColliderComponent(class Actor* owner, bool isTrigge);
	~ColliderComponent();

	class btPairCachingGhostObject* GetGhostObject() { return mpGhostObject; }
	class btCollisionShape* GetCollisionShape() { return mpColShape; }
	void Update(float deltaTime);
	bool IsTrigger() { return mIsTrigger; }

	bool IsStayEx(class btCollisionObject* pco) { return mIsStayEx[pco]; }
	void SetIsStayEx(class btCollisionObject* pco, bool isStay) { mIsStayEx[pco]= isStay; }

	void SetFriction(float f);
	float GetFriction();
	void SetRestitution(float f);
	float GetRestitution();

	Vector3 GetCenter() { return mCenter; }

	virtual void SetCollisionObject(class Vector3 center);
	virtual void SetCollisionObject(class Vector3 center, class Vector3 size);
	virtual void SetCollisionObject(class Vector3 center, class Vector2 size);
	virtual void SetCollisionObject(class Vector3 center, float radius);
	virtual void SetCollisionObject(class Vector3 center, float radius, float height);
	virtual void SetCollisionObject(Vector3 center, float radius, float height, float stepHeight, float slopeRadians);
	virtual void SetCollisionObject(class Vector3 center, class Vector3 normal, float constant);

protected:
	//class btGhostObject* mpGhostObject;
	class btPairCachingGhostObject* mpGhostObject;
	class btCollisionShape* mpColShape;
	 Vector3 mCenter;
	bool mIsTrigger;
	std::map<class btCollisionObject *, bool> mIsStayEx;

};
