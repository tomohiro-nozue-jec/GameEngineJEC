// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
//
// Add OnCollision* By Tomohiro Nozue
// Add OnTrigger* By Tomohiro Nozue
// ----------------------------------------------------------------

#include "Actor.h"
#include "Game.h"
#include "Component.h"
#include "InputSystem.h"
#include <algorithm>

Actor::Actor(Game* game, Actor *parent)
	:mState(EActive)
	, mGame(game)
	, mRecomputeWorldTransform(true)
	, mLayer("Default")
	, mName("")
{
	mGame->AddActor(this);
	mRootComponent = CreateComponent<SceneComponent>();
	if (parent)
	{
		mRootComponent->SetParent(parent->GetRootComponent());
	}
}

Actor::~Actor()
{
	//親がいたら自分（子）を親から分離
	mRootComponent->ClearParent();
	//子のアクターがいたら、子のアクターは切り離す
	mRootComponent->ClearChilds();

	mGame->RemoveActor(this);

	// Need to delete components
	// Because ~Component calls RemoveComponent, need a different style loop
	while (!mComponents.empty())
	{
		delete mComponents.back();
	}
}

void Actor::Start()
{
	StartActor();
	StartComponents();
}

void Actor::ProcessInput()
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->ProcessInput();
	}
}

void Actor::Update(float deltaTime)
{
	if (mState == EActive)
	{
		ComputeWorldTransform();

		UpdateComponents(deltaTime);
		UpdateActor(deltaTime);

		ComputeWorldTransform();
	}
}

void Actor::UpdateAfter(float deltaTime)
{
	if (mState == EActive)
	{
		ComputeWorldTransform();

		UpdateAfterComponents(deltaTime);
		UpdateAfterActor(deltaTime);

		ComputeWorldTransform();
	}
}

void Actor::StartComponents()
{
	for (auto comp : mComponents)
	{
		comp->Start();
	}
}

void Actor::UpdateComponents(float deltaTime)
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->Update(deltaTime);
	}
}

void Actor::UpdateAfterComponents(float deltaTime)
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->UpdateAfter(deltaTime);
	}
}

void Actor::SetRootComponent(SceneComponent* component)
{
	auto childs=mRootComponent->GetChilds();
	for (auto child : childs)
	{
		if( child != component)
			child->SetParent(component);
	}
	if (mRootComponent->GetParent())
	{
		component->SetParent(mRootComponent->GetParent());
		mRootComponent->GetParent()->DeleteChild(mRootComponent);
	}
	else
	{
		component->SetParentNull();
	}

	component->SetPosition(mRootComponent->GetPosition());
	component->SetRotation(mRootComponent->GetRotation());
	component->SetScale(mRootComponent->GetScale());	
	RemoveComponent(mRootComponent);

	mRootComponent = component;
}

void Actor::RotateToNewForward(const Vector3& forward)
{
	// Figure out difference between original (unit x) and new
	float dot = Vector3::Dot(Vector3::UnitX, forward);
	float angle = Math::Acos(dot);
	// Facing down X
	if (dot > 0.9999f)
	{
		SetRotation(Quaternion::Identity);
	}
	// Facing down -X
	else if (dot < -0.9999f)
	{
		SetRotation(Quaternion(Vector3::UnitZ, Math::Pi));
	}
	else
	{
		// Rotate about axis from cross product
		Vector3 axis = Vector3::Cross(Vector3::UnitX, forward);
		axis.Normalize();
		SetRotation(Quaternion(axis, angle));
	}
}

void Actor::ComputeWorldTransform()
{
	if (mRecomputeWorldTransform)
	{
		mRecomputeWorldTransform = false;
		mRootComponent->ComputeWorldTransform();

		// Inform components world transform updated
		for (auto comp : mComponents)
		{
			if (comp->GetActive())
				comp->OnUpdateWorldTransform();
		}
	}
}

void Actor::AddComponent(Component* component)
{
	// Find the insertion point in the sorted vector
	// (The first element with a order higher than me)
	int myOrder = component->GetUpdateOrder();
	auto iter = mComponents.begin();
	for (;
		iter != mComponents.end();
		++iter)
	{
		if (myOrder < (*iter)->GetUpdateOrder())
		{
			break;
		}
	}

	// Inserts element before position of iterator
	mComponents.insert(iter, component);
}

void Actor::RemoveComponent(Component* component)
{
	auto iter = std::find(mComponents.begin(), mComponents.end(), component);
	if (iter != mComponents.end())
	{
		mComponents.erase(iter);
	}
}


void Actor::OnCollisionEnter( const Collision& other)
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->OnCollisionEnter( other);
	}
}

void Actor::OnCollisionStay()
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->OnCollisionStay();
	}
}

void Actor::OnCollisionExit(const Collision& other)
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->OnCollisionExit( other);
	}

}

void Actor::OnTriggerEnter(const Collision& other)
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->OnTriggerEnter(other);
	}
}

void Actor::OnTriggerStay()
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->OnTriggerStay();
	}
}

void Actor::OnTriggerExit(const Collision& other)
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->OnTriggerExit( other);
	}
}

void Actor::OnCollisionEnter2D(const Collision2D& other)
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->OnCollisionEnter2D(other);
	}
}

void Actor::OnCollisionStay2D()
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->OnCollisionStay2D();
	}
}

void Actor::OnCollisionExit2D(const Collision2D& other)
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->OnCollisionExit2D(other);
	}

}

void Actor::OnTriggerEnter2D(const Collision2D& other)
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->OnTriggerEnter2D(other);
	}
}

void Actor::OnTriggerStay2D()
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->OnTriggerStay2D();
	}
}

void Actor::OnTriggerExit2D(const Collision2D& other)
{
	for (auto comp : mComponents)
	{
		if (comp->GetActive())
			comp->OnTriggerExit2D(other);
	}
}

