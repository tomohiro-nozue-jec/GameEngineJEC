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


class PhysBox2D
{
public:
	PhysBox2D(class Game* game);

	bool Initialize();
	void Shutdown();
	void Update(float deltaTime);

	// Add/remove box components from world
	void AddRigidBody2DComponent(class RigidBody2DComponent* pRigidBody2DComponent) {};
	void RemoveRigidBody2DComponent(class RigidBody2DComponent* pRigidBody2DComponent){};
	class b2Body * AddRigidBody2D(class b2BodyDef* pRigidBody2DDef);
	void RemoveRigidBody2D(class b2Body* pRigidBody2D);

	void AddCollider2DComponent(class Collider2DComponent* pCollider2DComponent);
	void RemoveCollider2DComponent(class Collider2DComponent* pCollider2DComponent);
	//void AddCollisionObject2D(class btCollisionObject* pCollisionObject);

	//void RemoveCollision2DObject(class btCollisionObject* pCollision2DObject);

private:
	class Game* mGame;
	std::vector<class RigidBody2DComponent*> mpRigidBody2DComponents;
	std::vector<class Collider2DComponent*> mpCollider2DComponents;

	//Box2Dの初期化
	class b2World *mpWorld;


	class MyContactListener *mpContactListener;
};


class Collision2D {
public:
	class b2Fixture* mFixture;
	Vector3 mPoint;
	Vector3 mNormal;
	class Actor* mActor;
	class RigidBody2DComponent* mRBComponet;
	Matrix4 mTransform;
};


#pragma warning(disable : 4099)
#include "box2d.h"
#pragma warning(default : 4099)
class MyContactListener : public b2ContactListener
{
public:
	void BeginContact(b2Contact* contact) override;
	bool StayContact(b2Contact* contact);
	void EndContact(b2Contact* contact) override;
};