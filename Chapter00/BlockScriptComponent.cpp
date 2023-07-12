#include "BlockScriptComponent.h"
#include "Actor.h"
#include "Game.h"
#include "MeshComponent.h"

BlockScriptComponent::BlockScriptComponent(Actor* owner, int updateOrder)
:Component(owner, updateOrder)
	, mLife(2)
{
	mRxObservableDead = mRxDead.get_observable();
}

void BlockScriptComponent::OnCollisionEnter(const Collision& other)
{
	printf("BlockScriptComponent::OnCollisionEnter\n");

	mLife--;
	if (mLife < 0) {
		mOwner->SetState(Actor::EDead);
		mRxDead.get_subscriber().on_next(1);
	}
}

void BlockScriptComponent::OnTriggerEnter(const Collision& other)
{
	printf("BlockScriptComponent::OnTriggerEnter\n");
}

