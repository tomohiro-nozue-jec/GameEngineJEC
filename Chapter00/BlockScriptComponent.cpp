#include "BlockScriptComponent.h"
#include "Actor.h"
#include "Game.h"
#include "MeshComponent.h"

BlockScriptComponent::BlockScriptComponent(Actor* owner, int updateOrder)
:Component(owner, updateOrder)
	, mLife(2)
{
}

void BlockScriptComponent::OnCollisionEnter(const Collision& other)
{
	printf("BlockScriptComponent::OnCollisionEnter\n");

	mLife--;
	if (mLife < 0) {
		mDestroyDelegate(1);
		mOwner->SetState(Actor::EDead);
	}
}

void BlockScriptComponent::OnTriggerEnter(const Collision& other)
{
	printf("BlockScriptComponent::OnTriggerEnter\n");
}

