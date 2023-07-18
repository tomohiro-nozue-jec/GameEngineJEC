// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma warning(disable:4099)

#include "PhysBox2D.h"
#include "Actor.h"
#include "box2d.h"
#include "Collider2DComponent.h"

PhysBox2D::PhysBox2D(Game* game)
	:mGame(game)
	, mpWorld(nullptr)
{
}

bool PhysBox2D::Initialize()
{
	// 重力の設定
	b2Vec2 gravity(0.f, -9.8f);

	// 物理世界の作成
	mpWorld = new b2World(gravity);

	//地面（テスト）
	//{
	//	b2EdgeShape ground;
	//	ground.SetTwoSided(
	//		b2Vec2(-1000.0f * 0.01f, -768.f * 0.5f * 0.01f),
	//		b2Vec2( 1000.0f * 0.01f, -768.f * 0.5f * 0.01f)
	//	);

	//	b2FixtureDef groundFixture;
	//	groundFixture.shape = &ground;

	//	b2BodyDef groundBodyDef;
	//	groundBodyDef.position.Set(0.0f, 0.0f);

	//	b2Body* groundBody = mpWorld->CreateBody(&groundBodyDef);
	//	groundBody->CreateFixture(&groundFixture);
	//}

	return true;
}

void PhysBox2D::Shutdown()
{
	if (mpWorld)
		delete mpWorld;
}

void PhysBox2D::Update(float deltaTime)
{
	// 物理世界の更新
	mpWorld->Step(deltaTime, 10, 4);
}

b2Body* PhysBox2D::AddRigidBody2D(b2BodyDef* pRigidBody2DDef)
{
	return mpWorld->CreateBody(pRigidBody2DDef);
}

void PhysBox2D::RemoveRigidBody2D(b2Body* pRigidBody2D)
{
	mpWorld->DestroyBody(pRigidBody2D);
}


void PhysBox2D::AddCollider2DComponent(Collider2DComponent* pCollider2DComponent)
{
	mpCollider2DComponents.push_back(pCollider2DComponent);
}

void PhysBox2D::RemoveCollider2DComponent(Collider2DComponent* pCollider2DComponent)
{
	auto iter = std::find(mpCollider2DComponents.begin(), mpCollider2DComponents.end(), pCollider2DComponent);
	if (iter != mpCollider2DComponents.end())
	{
		// Swap to end of vector and pop off (avoid erase copies)
		std::iter_swap(iter, mpCollider2DComponents.end() - 1);
		mpCollider2DComponents.pop_back();
	}
}



