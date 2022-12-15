#pragma once
#include "Component.h"
#include "JecMath.h"
#include <cstddef>
#include <unordered_map>
#include <string>

class AnimationControllerComponent : public Component
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] owner アクターインスタンスのポインタ
	* @param[in] updateOrder 更新処理の優先順位
	*/
	// (the lower the update order, the earlier the component updates)
	AnimationControllerComponent(class Actor* owner, int updateOrder = 10);

	/**
	* デストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	virtual ~AnimationControllerComponent();

	/**
	* 初期化処理
	*
	*/
	void Start() override;

	/**
	* 更新処理
	*
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*/
	void Update(float deltaTime) override;

	// Setters
	void SetSkeleton(const class Skeleton* sk) { mSkeleton = sk; }

	//
	void ChangeState(const std::string& name);

	// Add a new state to the map
	void RegisterState(class AnimationStateMachine* state);

protected:
	const class Skeleton* mSkeleton;

	// Maps name of state to AIState instance
	std::unordered_map<std::string, class AnimationStateMachine*> mStateMap;
	// Current state we're in
	class AnimationStateMachine* mCurrentState;
};
