// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <algorithm>
#include <vector>
#include <functional>
#include "JecMath.h"

class PhysWorldEx
{
public:
	PhysWorldEx(class Game* game);

	// Used to give helpful information about collision results
	struct CollisionInfo
	{
		// Point of collision
		Vector3 mPoint;
		// Normal at collision
		Vector3 mNormal;
		// Component collided with
		class RigidBodyComponent* mRigitBody;
		// Owning actor of componnet
		class Actor* mActor;
	};

	bool Initialize();
	void Shutdown();
	void Update(float deltaTime);

	// Add/remove box components from world
	void AddRigitBodyComponent(class RigidBodyComponent* pRigitBodyComponent);
	void RemoveRigitBodyComponent(class RigidBodyComponent* pRigitBodyComponent);
	void AddRigitBody(class btRigidBody* pRigitBody);
	void RemoveRigitBody(class btRigidBody* pRigitBody);

	void AddColliderComponent(class ColliderComponent* pColliderComponent);
	void RemoveColliderComponent(class ColliderComponent* pColliderComponent);
	void AddCollisionObject(class btCollisionObject* pCollisionObject);
	void AddCollisionObject(class btCollisionObject* pCollisionObject, int collisionFilterGroup, int collisionFilterMask);
	void RemoveCollisionObject(class btCollisionObject* pCollisionObject);
	void AddAction(class btActionInterface* controller);
	void RemoveAction(class btActionInterface* controller);
	void RayTest(Vector3& from, Vector3& to);

private:
	class Game* mGame;
	std::vector<class RigidBodyComponent*> mpRigitBodyComponents;
	std::vector<class ColliderComponent*> mpColliderComponents;

	class btBroadphaseInterface* mpBroadphase;
	class btDefaultCollisionConfiguration* mpCollisionConfiguration;
	class btCollisionDispatcher* mpDispatcher;
	class btSequentialImpulseConstraintSolver* mpSolver;
	class btDiscreteDynamicsWorld* mpWorld;

};

class Collision {
public:
	class btCollisionShape* mCollider;
	Vector3 mPoint;
	Vector3 mNormal;
	float	mImpulse;
	class Actor* mActor;
	class RigidBodyComponent* mRBComponet;
	Matrix4 mTransform;
};
