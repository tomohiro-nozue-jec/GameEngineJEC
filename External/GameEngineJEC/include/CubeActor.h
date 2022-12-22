// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Actor.h"

class CubeActor : public Actor
{
public:
	CubeActor(class Game* game, Actor* parent = nullptr);

private:
	class MeshComponent* mMeshComp;
};
