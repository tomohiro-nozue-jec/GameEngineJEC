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
* @file Actor.h
* @brief アクター
* @author  Sanjay Madhav
*/

#pragma once
#include <unordered_map>
#include <string>
#include <vector>
#include "JecMath.h"
#include <cstdint>
#include "SceneComponent.h"
#include "ColliderComponent.h"

class Actor
{
public:

	/** アクターの状態 */
	enum State
	{
		EActive,	/**< 動作中 */
		EPaused,	/**< 一時停止 */
		EDead		/**< 消滅 */
	};

	/**
	* コンストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	Actor(class Game* game, class Actor *parent= nullptr);

	/**
	* デストラクタ
	*
	*/
	virtual ~Actor();

	void Start();

	virtual void ProcessInput();

	// Starts all the components attached to the actor (not overridable)
	void StartComponents();
	// Any actor-specific start code (overridable)
	virtual void StartActor() {};

	// Update function called from Game (not overridable)
	void Update(float deltaTime);
	// Updates all the components attached to the actor (not overridable)
	void UpdateComponents(float deltaTime);
	// Any actor-specific update code (overridable)
	virtual void UpdateActor(float deltaTime) {};

	// Update function called from Game (not overridable)
	void UpdateAfter(float deltaTime);
	// Updates all the components attached to the actor (not overridable)
	void UpdateAfterComponents(float deltaTime);
	// Any actor-specific update code (overridable)
	virtual void UpdateAfterActor(float deltaTime) {};

	SceneComponent* GetRootComponent() { return mRootComponent; }
	void SetRootComponent(SceneComponent* component);

	const std::vector<class Component*>& GetComponents() const { return mComponents; }

	// Getters/setters
	/**
	* 位置情報を取得
	*
	* @return Vector3 アクターの位置情報
	*/
	const Vector3& GetPosition() const { return mRootComponent->GetPosition(); }
	/**
	* 位置情報を設定
	* @param[in] pos 位置情報
	* @return
	*/
	void SetPosition(const Vector3& pos) { mRootComponent->SetPosition(pos); mRecomputeWorldTransform = true; }

	/**
	* スケールの長さを取得
	* 
	* @return float スケールの長さ
	*/
	float GetScaleLength() const { return mRootComponent->GetScale().Length(); }
	/**
	* スケールを取得
	*
	* @return Vector3 スケール
	*/
	const Vector3& GetScale() const { return mRootComponent->GetScale(); }

	/**
	* スケールを設定
	* 
	* @param[in] スケール
	* @return
	*/
	virtual void SetScale(Vector3 scale) { mRootComponent->SetScale(scale); mRecomputeWorldTransform = true; }
	/**
	* スケールを設定
	*
	* @param[in] scale スケール
	* @return
	*/
	void SetScale(float scale) { mRootComponent->SetScale( Vector3(scale, scale, scale)); mRecomputeWorldTransform = true; }
	
	/**
	* 回転（クォータニオン）を取得
	*
	* @return Quaternion クォータニオン
	*/
	const Quaternion& GetRotation() const { return mRootComponent->GetRotation(); }
	/**
	* 回転（クォータニオン）を設定
	*
	* @param rotation クォータニオン
	*/
	void SetRotation(const Quaternion& rotation) { mRootComponent->SetRotation(rotation); mRecomputeWorldTransform = true; }
	
	/**
	* ワールド行列を計算
	*
	* @return
	*/
	void ComputeWorldTransform();
	/**
	* ワールド行列を取得
	*
	* @return Matrix4 ワールド行列
	*/
	const Matrix4& GetWorldTransform() const { return mRootComponent->GetWorldTransform(); }

	/**
	* 前方向のベクトルを取得
	*
	* @return Vector3 前方向のベクトル
	*/
	Vector3 GetForward() const { return Vector3::Transform(Vector3::Forward, mRootComponent->GetRotation()); }
	/**
	* 右方向のベクトルを取得
	*
	* @return Vector 右方向のベクトル
	*/
	Vector3 GetRight() const { return Vector3::Transform(Vector3::Right, mRootComponent->GetRotation()); }
	/**
	* 上方向のベクトルを取得
	*
	* @return Vector3 前方向のベクトル
	*/
	Vector3 GetUp() const { return Vector3::Transform(Vector3::Up, mRootComponent->GetRotation()); }

	/**
	* 指定方向に回転
	*
	* @param[in] forwad 向きたい方向
	*/
	void RotateToNewForward(const Vector3& forward);

	/**
	* 状態を取得
	*
	* @return State 状態
	*/
	State GetState() const { return mState; }
	/**
	* 状態を設定
	*
	* @param[in] state 状態
	*/
	void SetState(State state) { mState = state; }

	/**
	* Gameのインスタンスを取得
	*
	* @return Game Gameインスタンスのポインタ
	*/
	class Game* GetGame() { return mGame; }

	template<class TComponent>
	TComponent* CreateComponent(int updateOrder = 100)
	{
		TComponent* component = new TComponent(this, updateOrder);
		if (dynamic_cast<ColliderComponent*>(component) && !(dynamic_cast<ColliderComponent*>(mRootComponent)))
		{
			SetRootComponent(dynamic_cast<SceneComponent*>(component));
		}
		return component;
	}

	template<class TComponent>
	TComponent* CreateComponent(int updateOrder, class SceneComponent* parent = nullptr)
	{
		TComponent* component = new TComponent(this, updateOrder, parent);
		if (dynamic_cast<ColliderComponent*>(component) && !(dynamic_cast<ColliderComponent*>(mRootComponent)))
		{
			SetRootComponent(dynamic_cast<SceneComponent*>(component));
		}
		return component;
	}

	template<class TComponent>
	TComponent* CreateRootComponent(int updateOrder = 100)
	{
		TComponent* component = new TComponent(this, updateOrder);
		SetRootComponent(component);

		return component;
	}


	// Add/remove components
	/**
	* コンポーネントを追加
	*
	* @param[out] component 追加するコンポーネントのポインタ
	*/
	void AddComponent(class Component* component);
	/**
	* コンポーネントを削除
	*
	* @param[out] component 削除するするコンポーネントのポインタ
	*/
	void RemoveComponent(class Component* component);

	/**
	* 指定のコンポーネントを取得
	*
	* @return T* 指定のコンポーネントのポインタ 
	*/
	template <class T> T* GetComponent(void) const
	{
		T* component;

		for (auto comp : mComponents)
		{
			component = dynamic_cast<T*>(comp);
			if (component != nullptr)
				return component;
		}
		return nullptr;
	}

	/**
	* 指定のコンポーネントを複数取得
	*
	* @return T* 指定のコンポーネントのポインタが入ったVector
	*/
	template <class T> std::vector<T*>& GetComponents() const
	{
		T* component;
		std::vector<class T*> components;

		for (auto comp : mComponents)
		{
			component = dynamic_cast<T*>(comp);
			if (component != nullptr)
				components.push_back(dynamic_cast<T*>(comp));
		}
		return components;
	}

	/**
	* レイヤーを取得
	*
	* @return std::string レイヤーを取得
	*/
	std::string GetLayer() { return mLayer; }

	/**
	* 他の コライダ と接触したときに呼び出される
	* 
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnCollisionEnter(const class Collision &other);
	/**
	* 他の コライダ と接触中のときに呼び出される
	*
	*/
	virtual void OnCollisionStay();
	/**
	* 他の コライダ と離れたときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnCollisionExit(const class Collision &other);

	/**
	* 他の トリガーコリジョン と接触したときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnTriggerEnter(const class Collision& other);
	/**
	* 他の トリガーコリジョン と接触中のときに呼び出される
	*
	*/
	virtual void OnTriggerStay();
	/**
	* 他の トリガーコリジョン と離れたときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnTriggerExit(const class Collision& other);


	/**
	* 他の コライダ と接触したときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnCollisionEnter2D(const class Collision2D& other);
	/**
	* 他の コライダ と接触中のときに呼び出される
	*
	*/
	virtual void OnCollisionStay2D();
	/**
	* 他の コライダ と離れたときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnCollisionExit2D(const class Collision2D& other);

	/**
	* 他の トリガーコリジョン と接触したときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnTriggerEnter2D(const class Collision2D& other);
	/**
	* 他の トリガーコリジョン と接触中のときに呼び出される
	*
	*/
	virtual void OnTriggerStay2D();
	/**
	* 他の トリガーコリジョン と離れたときに呼び出される
	*
	* @param[out] other 衝突イベントと関連する Collision データ
	*/
	virtual void OnTriggerExit2D(const class Collision2D& other);


	/**
	* 名前を設定
	*
	* @param[in] name 名前を設定
	*/
	void SetName(const std::string name) { mName = name; }
	/**
	* 名前を取得
	*
	* @return std::string 名前を取得
	*/
	std::string GetName() { return mName; }

private:
	// Actor's state
	State mState;

	std::string mLayer;

	std::vector<class Component*> mComponents;
	class Game* mGame;

	SceneComponent* mRootComponent;

	std::string mName;
protected:
	bool mRecomputeWorldTransform;

};
