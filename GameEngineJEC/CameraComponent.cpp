// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "CameraComponent.h"
#include "Actor.h"
#include "Renderer.h"
#include "Game.h"
#include "AudioSystem.h"
#include "Texture.h"

CameraComponent::CameraComponent(Actor* owner, int updateOrder)
	:SceneComponent(owner, updateOrder)
	, mpTargetLookActor(nullptr)
	, mIsLookAt(false)
{
}

void CameraComponent::SetTargetLookActor(const Actor *pTarget, const Vector3& up)
{
	mpTargetLookActor = pTarget;
}


void CameraComponent::SetLookAt(const Vector3& pos, const Vector3& target, const Vector3& up)
{
	mIsLookAt = true;

	Matrix4 view = Matrix4::CreateLookAt(pos, target, up);  //ビュー行列を作成
	SetViewMatrix(view);                                    //ビュー行列を設定
}


void CameraComponent::SetViewMatrix(const Matrix4& view)
{
	// Pass view matrix to renderer and audio system
	Game* game = mOwner->GetGame();
	game->GetRenderer()->SetViewMatrix(view);
	game->GetAudioSystem()->SetListener(view);

	auto eye = mOwner->GetPosition() + mOwner->GetForward()*128.f;
	mOwner->GetGame()->GetRenderer()->SetDepthShadowEye(eye);
}

void CameraComponent::Update(float deltaTime)
{
}

void CameraComponent::UpdateAfter(float deltaTime)
{
	auto camMat = GetWorldTransform();
	Vector3 pos = camMat.GetTranslation();
	Vector3 target;
#if 0
	Vector3 up = Vector3::Transform(Vector3::Up, camMat);
#else
	Vector3 up = Vector3::UnitZ;
#endif

	if (!mIsLookAt) {
		target = Vector3::Transform(Vector3::Forward, camMat);
		if (mpTargetLookActor) {
			target = mpTargetLookActor->GetPosition();
		}
		else {
			target = Vector3::Transform(Vector3::Forward, camMat);
		}

		Matrix4 view = Matrix4::CreateLookAt(pos, target, up);  //ビュー行列を作成
		SetViewMatrix(view);                                    //ビュー行列を設定
	}
}
