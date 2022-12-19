#pragma once
#include "Component.h"
#include "JecMath.h"
#include <cstddef>
#include <unordered_map>
#include <string>
#include <any>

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
	AnimationControllerComponent(Actor* owner, int updateOrder = 10, const class Skeleton * skeleton = nullptr, class SkeletalMeshComponent * skeleMechSomp = nullptr);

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

	// Getters
	const class Skeleton* GetSkeleton() { return mSkeleton; }
	class SkeletalMeshComponent* GetSkeletalMeshComponent() { return mSkeleMechComp; }

	//
	void ChangeState(const std::string& name);

	// Add a new state to the map
	void RegisterState(class AnimationStateMachine* state);

	std::unordered_map<std::string, std::any> mBlackBoard;
	template<class InBB>
	void SetParam(const std::string& name, InBB param) { mBlackBoard[name] = param; }
	template<class OutBB>
	OutBB GetParam(const std::string& name) { return any_cast<OutBB>(mBlackBoard[name]); }

protected:
	const class Skeleton* mSkeleton;	//アニメーションブレンド機能追加時に必要のため、現状はまだ未使用。
	class SkeletalMeshComponent* mSkeleMechComp;

	// Maps name of state to AIState instance
	std::unordered_map<std::string, class AnimationStateMachine*> mStateMap;
	// Current state we're in
	class AnimationStateMachine* mCurrentState;

};
