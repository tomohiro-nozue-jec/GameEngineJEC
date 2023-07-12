// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"
#include "JecMath.h"
#include <cstddef>
#include <unordered_map>
#include <string>
#include <any>

class StateMachineControllerComponent : public Component
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] owner アクターインスタンスのポインタ
	* @param[in] updateOrder 更新処理の優先順位
	*/
	// (the lower the update order, the earlier the component updates)
	StateMachineControllerComponent(Actor* owner, int updateOrder = 100);

	/**
	* デストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	virtual ~StateMachineControllerComponent();

	/**
	* 初期化処理
	*
	*/
	void Start()  override;

	/**
	* 更新処理
	*
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*/
	void Update(float deltaTime) override;

	//
	void ChangeState(const std::string& name);

	// Add a new state to the map
	void RegisterState(class StateMachine* state);

	std::unordered_map<std::string, std::any> mBlackBoard;
	template<class InBB>
	void SetParam(const std::string& name, InBB param) { mBlackBoard[name] = param; }
	template<class OutBB>
	OutBB GetParam(const std::string& name) { return any_cast<OutBB>(mBlackBoard[name]); }

protected:
	// Maps name of state to AIState instance
	std::unordered_map<std::string, class StateMachine*> mStateMap;

	// Current state we're in
	class StateMachine* mCurrentState;

	//Startの前にChageStateを開始させてないため用
	std::string mChangeStateNameAtStart;
};
