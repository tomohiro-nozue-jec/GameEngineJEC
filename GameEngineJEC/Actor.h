// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

/**
* @file Actor.cpp
* @brief アクター
* @author  Sanjay Madhav
* @date
*
* @details アクター
* @note 補足説明とかメモ
*/

#pragma once
#include <unordered_map>
#include <string>
#include <vector>
#include "Math.h"
#include <cstdint>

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
	* @param[out] game Gameのインスタンス
	*/
	Actor(class Game* game);

	/**
	* デストラクタ
	*
	*/
	virtual ~Actor();

	// Start function called from Game (not overridable)
	void StartComponents();
	// Update function called from Game (not overridable)
	void Update(float deltaTime);
	// Updates all the components attached to the actor (not overridable)
	void UpdateComponents(float deltaTime);
	// Any actor-specific update code (overridable)
	virtual void UpdateActor(float deltaTime);

	// ProcessInput function called from Game (not overridable)
	void ProcessInput(const struct InputState& state);
	// Any actor-specific input code (overridable)
	virtual void ActorInput(const struct InputState& state);

	// Getters/setters
	/**
	* 位置情報を取得
	*
	* @return Vector3 アクターの位置情報
	*/
	const Vector3& GetPosition() const { return mPosition; }
	/**
	* 位置情報を設定
	* @param[in] pos 位置情報
	* @return
	*/
	void SetPosition(const Vector3& pos) { mPosition = pos; mRecomputeWorldTransform = true; }

	/**
	* スケールの長さを習得
	* 
	* @return float スケールの長さ
	*/
	float GetScaleLength() const { return mScale.Length(); }
	/**
	* スケールを習得
	*
	* @return Vector3 スケール
	*/
	const Vector3& GetScale() const { return mScale; }

	/**
	* スケールを設定
	* 
	* @param[in] スケール
	* @return
	*/
	virtual void SetScale(Vector3 scale) { mScale = scale;  mRecomputeWorldTransform = true; }
	/**
	* スケールを設定
	*
	* @param[in] スケール
	* @return
	*/
	void SetScale(float scale) { mScale = Vector3(scale, scale, scale);  mRecomputeWorldTransform = true; }
	
	/**
	* 回転（クォータニオン）を習得
	*
	* @return Quaternion クォータニオン
	*/
	const Quaternion& GetRotation() const { return mRotation; }
	/**
	* 回転（クォータニオン）を設定
	*
	* @param Quaternion クォータニオン
	*/
	void SetRotation(const Quaternion& rotation) { mRotation = rotation;  mRecomputeWorldTransform = true; }
	
	/**
	* ワールド行列を計算
	*
	* @return
	*/
	void ComputeWorldTransform();
	/**
	* ワールド行列を習得
	*
	* @return Matrix4 ワールド行列
	*/
	const Matrix4& GetWorldTransform() const { return mWorldTransform; }

	Vector3 GetForward() const { return Vector3::Transform(Vector3::UnitX, mRotation); }
	Vector3 GetRight() const { return Vector3::Transform(Vector3::UnitY, mRotation); }

	void RotateToNewForward(const Vector3& forward);

	State GetState() const { return mState; }
	void SetState(State state) { mState = state; }

	class Game* GetGame() { return mGame; }


	// Add/remove components
	void AddComponent(class Component* component);
	void RemoveComponent(class Component* component);
	template <class T> T* GetComponent(void){
		T* component;

		for (auto comp : mComponents)
		{
			component = dynamic_cast<T*>(comp);
			if (component != nullptr)
				return component;
		}
		return nullptr;
	}

	std::string GetLayer() { return mLayer; }

	virtual void OnCollisionEnter(const class Collision &other);
	virtual void OnCollisionStay();
	virtual void OnCollisionExit(const class Collision &other);

	virtual void OnTriggerEnter(const class Collision& other);
	virtual void OnTriggerStay();
	virtual void OnTriggerExit(const class Collision& other);

private:
	// Actor's state
	State mState;

	// Transform
	Matrix4 mWorldTransform;
	Vector3 mPosition;
	Quaternion mRotation;
	Vector3 mScale;

	std::string mLayer;

	std::vector<class Component*> mComponents;
	class Game* mGame;

protected:
	bool mRecomputeWorldTransform;
};
