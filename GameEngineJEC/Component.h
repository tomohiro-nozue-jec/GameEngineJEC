// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
//
// Add OnCollision* By Tomohiro Nozue
// Add OnTrigger* By Tomohiro Nozue
// ----------------------------------------------------------------

/**
* @file component.h
* @brief コンポーネント
* @author  Sanjay Madhav
*/

#pragma once
#include <cstdint>
#include <string>

class Component
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] owner アクターインスタンスのポインタ
	* @param[in] updateOrder 更新処理の優先順位
	*/
	// (the lower the update order, the earlier the component updates)
	Component(class Actor* owner, int updateOrder = 100);

	/**
	* デストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	virtual ~Component();

	/**
	* 初期化処理
	*
	*/
	virtual void Start() {}

	/**
	* 更新処理
	*
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*/
	virtual void Update(float deltaTime) {}

	/**
	* 更新処理（後）
	*
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*/
	virtual void UpdateAfter(float deltaTime) {}

	/**
	* インプット情報
	*
	* @param[in] state インプット情報
	*/
	virtual void ProcessInput() {}

	// Called when world transform changes
	/**
	* ワールド行列更新時に呼ばれる
	*
	*/
	virtual void OnUpdateWorldTransform() {}

	/**
	* 他の コライダ と接触したときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnCollisionEnter(const class Collision& other) {}
	/**
	* 他の コライダ と接触中のときに呼び出される
	*
	*/
	virtual void OnCollisionStay() {}
	/**
	* 他の コライダ と離れたときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnCollisionExit(const class Collision& other) {}

	/**
	* 他の トリガーコリジョン と接触したときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnTriggerEnter(const class Collision& other) {}
	/**
	* 他の トリガーコリジョン と接触中のときに呼び出される
	*
	*/
	virtual void OnTriggerStay() {}
	/**
	* 他の トリガーコリジョン と離れたときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnTriggerExit(const class Collision& other) {}

	/**
	* 他の コライダ と接触したときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnCollisionEnter2D(const class Collision2D& other) {}
	/**
	* 他の コライダ と接触中のときに呼び出される
	*
	*/
	virtual void OnCollisionStay2D() {}
	/**
	* 他の コライダ と離れたときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnCollisionExit2D(const class Collision2D& other) {}

	/**
	* 他の トリガーコリジョン と接触したときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnTriggerEnter2D(const class Collision2D& other) {}
	/**
	* 他の トリガーコリジョン と接触中のときに呼び出される
	*
	*/
	virtual void OnTriggerStay2D() {}
	/**
	* 他の トリガーコリジョン と離れたときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnTriggerExit2D(const class Collision2D& other) {}

	/**
	* 保持者であるアクターのポインターを取得
	*
	* @return Actor* 保持者であるアクターのポインター
	*/
	class Actor* GetOwner() const { return mOwner; }

	/**
	* 保持者であるアクターのポインターを取得
	*
	* @return int 更新処理の優先順位
	*/
	int GetUpdateOrder() const { return mUpdateOrder; }

	/**
	* 名前を設定
	*
	* @param[in] name 名前を設定
	*/
	void SetName(const std::string& name) { mName = name; }
	/**
	* 名前を取得
	*
	* @return std::string 名前を取得
	*/
	const std::string& GetName() const { return mName; }

	/**
	* アクティブ状態を設定
	*
	* @param[in] active trueでアクティブ、falseで非アクティブ
	*/
	void SetActive(bool active) { mIsActive = active; }

	/**
	* アクティブ状態を取得
	*
	* @return bool アクティブならtrue、非アクティブならfalse
	*/
	bool GetActive() const { return mIsActive; }

protected:
	/**
	* 保持者であるアクターのポインタ
	*/
	class Actor* mOwner;

	/**
	* 更新処理の優先順位
	*/
	int mUpdateOrder;

private:
	/**
	* コンポーネント名
	*/
	std::string mName;

	/**
	* アクティブ状態
	*/
	bool mIsActive;
};
