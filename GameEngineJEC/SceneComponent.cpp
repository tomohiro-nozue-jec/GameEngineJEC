// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "SceneComponent.h"
#include "Actor.h"
#include "Game.h"


SceneComponent::SceneComponent(Actor* owner, int updateOrder,class SceneComponent* parent)
	:Component(owner, updateOrder)
	,mRecomputeWorldTransform(true)
	,mPosition(Vector3::Zero)
	,mRotation(Quaternion::Identity)
	,mScale(Vector3(1, 1, 1))
	,mParent(parent)
{
	if (parent) {
		mParent = parent;
		mParent->AddChild(this);
	}
	else if ( mOwner->GetRootComponent())
	{
		mParent = mOwner->GetRootComponent();
		mParent->AddChild(this);
	}
}

SceneComponent::~SceneComponent()
{
}

void SceneComponent::ComputeWorldTransform( bool force)
{
	if (mRecomputeWorldTransform || force)
	{
		mRecomputeWorldTransform = false;
		
		// Scale, then rotate, then translate
		auto localTransform = Matrix4::CreateScale(mScale);
		localTransform *= Matrix4::CreateFromQuaternion(mRotation);
		localTransform *= Matrix4::CreateTranslation(mPosition);

		if (mParent != nullptr) 
			mWorldTransform = localTransform * mParent->GetWorldTransform();
		else
			mWorldTransform = localTransform;

		//親が変更されたら、子のマトリックスも強制的に再計算
		for (auto child : mChilds)
		{
			child->ComputeWorldTransform(true);
		}
	}
}

void SceneComponent::AddChild(SceneComponent* child)
{
	mChilds.emplace_back(child);
}

void SceneComponent::DeleteChild(SceneComponent*  child)
{
	// Is it in actors?
	auto iter = std::find(mChilds.begin(), mChilds.end(), child);
	if (iter != mChilds.end())
	{
		// Swap to end of vector and pop off (avoid erase copies)
		std::iter_swap(iter, mChilds.end() - 1);
		mChilds.pop_back();
	}
}

void SceneComponent::SetParent(SceneComponent* parent)
{
	if (parent) {
		mParent = parent;
		mParent->AddChild(this);
	}
	else if (mOwner->GetRootComponent())
	{
		mParent = mOwner->GetRootComponent();
		mParent->AddChild(this);
	}
}

void SceneComponent::SetParentNull()
{
	mParent = nullptr;
}

SceneComponent* SceneComponent::GetParent()
{
	return mParent;
}

void SceneComponent::ClearParent()
{
	if( mParent) 
	{
		mParent->DeleteChild(this);
		mParent = nullptr;
	}
}

void SceneComponent::ClearChilds()
{
	for (auto child : mChilds)
	{
		//Actorの親子関係だけ切り離す。
		//※自身にぶら下がっている（つまり同じActorを親とする）Sceneコンポーネントは
		//　そのままにしておく。Deleteでよばれるので
		if (child->GetOwner()->GetRootComponent() != this)
			child->SetParent(nullptr);
	}
	mChilds.clear();
}
