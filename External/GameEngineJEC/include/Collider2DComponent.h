// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"
#include "JecMath.h"
#include <map>

class Collider2DComponent : public Component
{
public:
	Collider2DComponent(class Actor* owner, int updateOrder = 100);
	~Collider2DComponent();

	//class btPairCachingGhostObject* GetGhostObject() { return mpGhostObject; }
	//class btCollisionShape* GetCollisionShape() { return mpColShape; }

	class b2Body* GetBody() { return mpBody; }

	void Update(float deltaTime);

	void SetIsTrigger(bool isTrigger) { mIsTrigger = isTrigger; }
	bool IsTrigger() { return mIsTrigger; }

	void SetIsRigidBody(bool isRigidBody) { mIsRigidBody = isRigidBody; }

	bool IsStayEx(class b2Body* pco) { return mIsStayEx[pco]; }
	void SetIsStayEx(class b2Body* pco, bool isStay) { mIsStayEx[pco]= isStay; }

	bool IsEnter(class b2Body* pco) {
		if (mCount[pco] == 0) {
			return true;
		}
		else {
			return false;
		}
	}
	bool IsStay(class b2Body* pco) {
		if (mCount[pco] > 0) {
			return true;
		}
		else {
			return false;
		}
	}

	bool IsExit(class b2Body* pco) {
		if (mCount[pco] > 0) {
			return true;
		}
		else {
			return false;
		}
	}
	void IncCount(class b2Body* pco) { mCount[pco]++; }
	void ClearCount(class b2Body* pco) { mCount[pco]= 0; }

	//void SetFriction(float f);
	//float GetFriction();
	//void SetRestitution(float f);
	//float GetRestitution();

	Vector3 GetCenter() { return mCenter; }

	void InitCollisionObject(const class Vector3& center, float width, float height);

protected:

	class b2Body* mpBody;
	//class b2PolygonShape *mpolygonShape;
	Vector3 mCenter;
	bool mIsTrigger;
	bool mIsRigidBody;
	std::map<class b2Body*, bool> mIsStayEx;
	std::map<class b2Body*, int> mCount;
};
