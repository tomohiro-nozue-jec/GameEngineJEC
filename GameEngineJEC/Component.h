// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <cstdint>

class Component
{
public:
	// Constructor
	// (the lower the update order, the earlier the component updates)
	Component(class Actor* owner, int updateOrder = 100);
	// Destructor
	virtual ~Component();
	// Start this component
	virtual void Start() {}
	// Update this component by delta time
	virtual void Update(float deltaTime);
	// Process input for this component
	virtual void ProcessInput(const struct InputState& state) {}
	// Called when world transform changes
	virtual void OnUpdateWorldTransform() { }

	virtual void OnCollisionEnter(const class Collision& other);
	virtual void OnCollisionStay();
	virtual void OnCollisionExit(const class Collision& other);

	virtual void OnTriggerEnter(const class Collision& other);
	virtual void OnTriggerStay();
	virtual void OnTriggerExit(const class Collision& other);



	class Actor* GetOwner() { return mOwner; }
	int GetUpdateOrder() const { return mUpdateOrder; }
protected:
	// Owning actor
	class Actor* mOwner;
	// Update order of component
	int mUpdateOrder;
};
