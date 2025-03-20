// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "SceneComponent.h"
#include "JecMath.h"

class CameraComponent : public SceneComponent
{
private:
	const Actor* mpTargetLookActor;

	//旧仕様のためのフラグ（まだカメラがシーンコンポーネントの派生でなかったとき、直接pos, target, upを設定していた）
	bool mIsLookAt;
public:
	CameraComponent(class Actor* owner, int updateOrder = 100);

	void SetTargetLookActor(const Actor* target, const Vector3& up = Vector3::UnitZ);
	void SetLookAt(const Vector3& pos, const Vector3& target, const Vector3& up=Vector3::UnitZ);
	void SetViewMatrix(const Matrix4& view);

	void Update(float deltaTime) override;
	void UpdateAfter(float deltaTime) override;
};
