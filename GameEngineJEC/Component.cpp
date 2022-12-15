// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Component.h"
#include "Actor.h"

Component::Component(Actor* owner, int updateOrder)
	:mOwner(owner)
	,mUpdateOrder(updateOrder)
{
	// Add to actor's vector of components
	mOwner->AddComponent(this);
}

Component::~Component()
{
	mOwner->RemoveComponent(this);
}

void Component::Start()
{
}

void Component::UpdatePre(float deltaTime)
{
}

void Component::Update(float deltaTime)
{
}

void Component::UpdateAfter(float deltaTime)
{
}

void Component::OnCollisionEnter(const Collision& other) {}
void Component::OnCollisionStay() {}
void Component::OnCollisionExit(const Collision& other) {}

void Component::OnTriggerEnter(const Collision& other) {}
void Component::OnTriggerStay() {}
void Component::OnTriggerExit(const Collision& other) {}

