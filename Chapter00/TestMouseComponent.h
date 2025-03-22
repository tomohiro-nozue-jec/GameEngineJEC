#pragma once
#include "Component.h"

class TestMouseComponent : public Component
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] owner アクターインスタンスのポインタ
	* @param[in] updateOrder 更新処理の優先順位
	*/
	TestMouseComponent(class Actor* owner, int updateOrder = 100);

	/**
	* デストラクタ
	*
	*/
	virtual ~TestMouseComponent();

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
	void ProcessInput(const struct InputState &state) override;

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
	void OnCollisionEnter(const class Collision &other) override;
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
	void OnCollisionExit(const class Collision &other) override;

	/**
	* 他のトリガーコリジョンと接触したときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	void OnTriggerEnter(const class Collision &other) override;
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
	void OnTriggerExit(const class Collision &other) override;

	/**
	* 他のコライダと接触したときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	void OnCollisionEnter2D(const class Collision2D &other) override;
	/**
	* 他のコライダと接触中のときに呼び出される
	*
	*/	
	void OnCollisionStay2D() override;
	/**
	* 他のコライダと離れたときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	void OnCollisionExit2D(const class Collision2D &other) override;

	/**
	* 他のトリガーコリジョンと接触したときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	void OnTriggerEnter2D(const class Collision2D &other) override;
	/**
	* 他のトリガーコリジョンと接触中のときに呼び出される
	*
	*/
	void OnTriggerStay2D() override;
	/**
	* 他のトリガーコリジョンと離れたときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	void OnTriggerExit2D(const class Collision2D &other) override;
protected:

	Vector2 mPrePos;
	class RigidBody2DComponent* pmRigidBody2D;
};
