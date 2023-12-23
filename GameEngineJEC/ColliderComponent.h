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
#include "BulletDynamics\Dynamics\btActionInterface.h"
#include <map>

class ColliderComponent : public Component, public btActionInterface
{
public:
	ColliderComponent(class Actor* owner, int updateOrder = 100);
	~ColliderComponent();

	class btPairCachingGhostObject* GetGhostObject() { return mpGhostObject; }
	void RemoveGhostObject();
	class btCollisionShape* GetCollisionShape() { return mpColShape; }
	void Update(float deltaTime);

	void SetIsTrigger(bool isTrigger) { mIsTrigger = isTrigger; }
	bool IsTrigger() { return mIsTrigger; }

	void SetIsRigidBody(bool isRigidBody) { mIsRigidBody = isRigidBody; }

	bool IsStayEx(class btCollisionObject* pco) { return mIsStayEx[pco]; }
	void SetIsStayEx(class btCollisionObject* pco, bool isStay) { mIsStayEx[pco]= isStay; }

	bool IsEnter(class btCollisionObject* pco) {
		if (mCount[pco] == 0) {
			return true;
		}
		else {
			return false;
		}
	}
	bool IsStay(class btCollisionObject* pco) {
		if (mCount[pco] > 0) {
			return true;
		}
		else {
			return false;
		}
	}

	bool IsExit(class btCollisionObject* pco) {
		if (mCount[pco] > 0) {
			return true;
		}
		else {
			return false;
		}
	}
	void IncCount(class btCollisionObject* pco) { mCount[pco]++; }
	void ClearCount(class btCollisionObject* pco) { mCount[pco]= 0; }

	void SetFriction(float f);
	float GetFriction();
	void SetRestitution(float f);
	float GetRestitution();

	Vector3 GetCenter() { return mCenter; }

	virtual void InitCollisionObject(const class Vector3& center) {};
	virtual void InitCollisionObject(const class Vector3& center, const class Vector3& size) {};
	virtual void InitCollisionObject(const class Vector3& center, const class Vector2& size) {};
	virtual void InitCollisionObject(const class Vector3& center, float radius) {};
	virtual void InitCollisionObject(const class Vector3& center, float radius, float height) {};
	virtual void InitCollisionObject(const class Vector3& center, float height, float width, float depth) {};
	virtual void InitCollisionObject(const class Vector3& center, const class Vector3& normal, float constant) {};

	void updateAction(class btCollisionWorld* collisionWorld, btScalar deltaTimeStep)override;
	void debugDraw(btIDebugDraw* debugDrawer) override {}

protected:
	//class btGhostObject* mpGhostObject;
	class btPairCachingGhostObject* mpGhostObject;
	class btCollisionShape* mpColShape;
	 Vector3 mCenter;
	bool mIsTrigger;
	bool mIsRigidBody;
	std::map<class btCollisionObject *, bool> mIsStayEx;
	std::map<class btCollisionObject*, int> mCount;

};
