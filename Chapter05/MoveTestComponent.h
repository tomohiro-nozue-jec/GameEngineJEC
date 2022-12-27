#pragma once
#include "Component.h"

class MoveTestComponent : public Component
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] owner アクターインスタンスのポインタ
	* @param[in] updateOrder 更新処理の優先順位
	*/
	// (the lower the update order, the earlier the component updates)
	MoveTestComponent(class Actor* owner, int updateOrder = 10);

	/**
	* デストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	virtual ~MoveTestComponent();

	/**
	* 初回処理
	*
	*/
	void Start() override;

	/**
	* 更新処理
	*
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*/
	void Update(float deltaTime) override;

	/**
	* 更新後処理
	*
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*/
	void UpdateAfter(float deltaTime) override;

	/**
	* インプット情報
	*
	* @param[in] state インプット情報
	*/
	void ProcessInput(const struct InputState& state) override;

	/**
	* ワールド行列更新時に呼ばれる
	*
	*/
	void OnUpdateWorldTransform() override;

	/**
	* 他のコライダと接触したときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	void OnCollisionEnter(const class Collision& other) override;
	/**
	* 他のコライダと接触中のときに呼び出される
	*
	*/	
	void OnCollisionStay() override;
	/**
	* 他のコライダと離れたときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	void OnCollisionExit(const class Collision& other) override;

	/**
	* 他のトリガーコリジョンと接触したときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	void OnTriggerEnter(const class Collision& other) override;
	/**
	* 他のトリガーコリジョンと接触中のときに呼び出される
	*
	*/
	void OnTriggerStay() override;
	/**
	* 他のトリガーコリジョンと離れたときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	void OnTriggerExit(const class Collision& other) override;

	float GetAngularSpeed() const { return mAngularSpeed; }
	float GetForwardSpeed() const { return mForwardSpeed; }
	float GetStrafeSpeed() const { return mStrafeSpeed; }
	void SetAngularSpeed(float speed) { mAngularSpeed = speed; }
	void SetForwardSpeed(float speed) { mForwardSpeed = speed; }
	void SetStrafeSpeed(float speed) { mStrafeSpeed = speed; }

protected:
	float mAngularSpeed;
	float mForwardSpeed;
	float mStrafeSpeed;
};
