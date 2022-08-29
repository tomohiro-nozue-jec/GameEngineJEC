// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <unordered_map>
#include <string>
#include <vector>
#include "Math.h"
#include <cstdint>

class Actor
{
public:
	enum State
	{
		EActive,
		EPaused,
		EDead
	};

	Actor(class Game* game);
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
	const Vector3& GetPosition() const { return mPosition; }
	void SetPosition(const Vector3& pos) { mPosition = pos; mRecomputeWorldTransform = true; }
	float GetScaleLength() const { return mScale.Length(); }
	const Vector3& GetScale() const { return mScale; }
	virtual void SetScale(Vector3 scale) { mScale = scale;  mRecomputeWorldTransform = true; }
	void SetScale(float scale) { mScale = Vector3(scale, scale, scale);  mRecomputeWorldTransform = true; }
	const Quaternion& GetRotation() const { return mRotation; }
	void SetRotation(const Quaternion& rotation) { mRotation = rotation;  mRecomputeWorldTransform = true; }
	
	void ComputeWorldTransform();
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
