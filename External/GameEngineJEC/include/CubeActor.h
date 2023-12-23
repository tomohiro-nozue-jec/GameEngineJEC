// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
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
	void InitObject(float x, float y, float z);

private:
	class MeshComponent* mMeshComp;
};
