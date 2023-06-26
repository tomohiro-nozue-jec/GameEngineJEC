// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "StateMachineControllerComponent.h"

class AIControllerComponent : public StateMachineControllerComponent
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] owner アクターインスタンスのポインタ
	* @param[in] updateOrder 更新処理の優先順位
	*/
	// (the lower the update order, the earlier the component updates)
	AIControllerComponent(class Actor* owner, int updateOrder = 100);

	/**
	* デストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	virtual ~AIControllerComponent();

	template<class TStateMachine>
	void CreateStateMachine()
	{
		this->RegisterState(new TStateMachine(this));
	}

protected:

};
