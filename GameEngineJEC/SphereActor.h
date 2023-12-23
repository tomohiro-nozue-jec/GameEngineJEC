// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Actor.h"

class SphereActor : public Actor
{
public:
	SphereActor(class Game* game, Actor* parent = nullptr);
	void InitObject(float radius);

private:
	class MeshComponent* mMeshComp;
};
