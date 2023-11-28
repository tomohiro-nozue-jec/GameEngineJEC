// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Actor.h"

class CapsuleActor : public Actor
{
public:
	CapsuleActor(class Game* game, Actor* parent = nullptr);
	void InitObject( float radius, float height);

private:
	class MeshComponent* mSphereTopMeshComp;
	class MeshComponent* mSphereBottomMeshComp;
	class MeshComponent* mCylinderMeshComp;
};
