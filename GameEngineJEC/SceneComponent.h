// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"
#include "JecMath.h"
#include <algorithm>
#include <vector>
#include <cstddef>

class SceneComponent : public Component
{
public:
	SceneComponent(class Actor* owner, int updateOrder = 100, class SceneComponent *parent= nullptr);
	~SceneComponent();

	void ComputeWorldTransform( bool force= false);

	void SetScale(Vector3 scale) { mScale = scale; mRecomputeWorldTransform = true; }
	void SetPosition(Vector3 pos) { mPosition = pos; mRecomputeWorldTransform = true; }
	void SetRotation(Quaternion qt) { mRotation = qt; mRecomputeWorldTransform = true; }

	const Matrix4& GetWorldTransform() const { return mWorldTransform; }
	const Vector3& GetScale() const { return mScale; }
	const Vector3& GetPosition() const { return mPosition; }
	const Quaternion& GetRotation() const { return mRotation; }

	void SetParent(class SceneComponent* parent = nullptr);
	void SetParentNull();
	class SceneComponent* GetParent();
	void ClearParent();

	void AddChild(SceneComponent* child);
	void DeleteChild(SceneComponent* child);
	void ClearChilds();
	std::vector<SceneComponent*> GetChilds() { return mChilds; }

protected:
	SceneComponent* mParent;
	std::vector< class SceneComponent* > mChilds;

	bool mRecomputeWorldTransform;

	// Transform
	Matrix4 mWorldTransform;
	Vector3 mPosition;
	Quaternion mRotation;
	Vector3 mScale;

};
