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
	AIControllerComponent(class Actor* owner, int updateOrder = 10);

	/**
	* デストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	virtual ~AIControllerComponent();

protected:

};
