// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "StateMachineControllerComponent.h"

class AnimationControllerComponent : public StateMachineControllerComponent
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] owner アクターインスタンスのポインタ
	* @param[in] updateOrder 更新処理の優先順位
	*/
	// (the lower the update order, the earlier the component updates)
	AnimationControllerComponent(Actor* owner, int updateOrder = 100);

	/**
	* デストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	virtual ~AnimationControllerComponent();

	void InitAnimationController(const class Skeleton* skeleton = nullptr, class SkeletalMeshComponent* skeleMechSomp = nullptr);


	// Setters
	void SetSkeleton(const class Skeleton* sk) { mSkeleton = sk; }

	// Getters
	const class Skeleton* GetSkeleton() { return mSkeleton; }
	class SkeletalMeshComponent* GetSkeletalMeshComponent() { return mSkeleMechComp; }

	template<class TStateMachine>
	void CreateStateMachine(class Animation const* anim)
	{
		this->RegisterState(new TStateMachine(this, anim));

	}

protected:
	const class Skeleton* mSkeleton;	//アニメーションブレンド機能追加時に必要のため、現状はまだ未使用。
	class SkeletalMeshComponent* mSkeleMechComp;
};
