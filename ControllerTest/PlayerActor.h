#pragma once
#include "GameEngineJEC.h"

class PlayerActor : public PawnActor
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	PlayerActor(class Game* game, Actor* parent = nullptr);

	/**
	* デストラクタ
	*
	*/
	~PlayerActor();

	/**
	* 初回処理
	*
	*/
	void StartActor() override;

	/**
	* 更新後処理
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*
	*/
	void UpdateAfterActor(float deltaTime) override;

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

	void SetForwardSpeed(const float forwardSpeed) { mForwardSpeed = forwardSpeed; }
	const float GetForwardSpeed() const { return mForwardSpeed; }
	void SetAngularSpeed(const float angularSpeed) { mAngularSpeed = angularSpeed; }

	void Jump();
	void MoveForward(float forwad);
	void MoveRight(float right);
	void Attack();
private:
	float	mForwardSpeed;
	float	mAngularSpeed;

};
