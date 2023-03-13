// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
//
// Add SceneManager By Tomohiro Nozue
// ----------------------------------------------------------------

#include "GameEngineJec.h"
#include "GameScene.h"

#include "Recast.h"
#include "DetourNavMesh.h"
#include "DetourNavMeshBuilder.h"

#if 0
// 独自フォーマットのメッシュデータの配列
const float verts[] = {
     0.5, 0.0, 0.5,
    -0.5, 0.0,-0.5,
    -0.5, 0.0, 0.5,
     0.5, 0.0, 0.5,
     0.5, 0.0,-0.5,
    -0.5, 0.0,-0.5,
};

const unsigned char triAreaIDs[] = {
    0,1,2,
    3,4,5
};

int numTris = 2;

// ナビメッシュを作成する関数
dtNavMesh* CreateNavMesh(float cellSize, float cellHeight, float agentHeight, float agentRadius, float agentMaxClimb)
{
    rcContext ctx;

    float bmin[3];
    float bmax[3];
    rcCalcBounds(verts, 3, bmin, bmax);

    int width;
    int height;
    // コンテキストを作成
    rcCalcGridSize(bmin, bmax, cellSize, &width, &height);

    rcHeightfield solid;
    rcRasterizeTriangles(&ctx, &verts[0], &triAreaIDs[0], numTris, solid);

    // 独自フォーマットのメッシュデータをRecastの内部データ構造に変換
    rcCreateHeightfield(&ctx, solid, width, height, bmin, bmax, cellSize, cellHeight);
}
#endif

GameMain::GameMain():Game()
{
}

bool GameMain::Initialize()
{
	Game::Initialize();

	SetScene(std::make_unique<GameScene>(this));
#if 0
	{
        dtNavMesh* navMesh = CreateNavMesh(1.0f, 2.0f, 3.0f, 4.0f, 5.0f);
	}
#endif

	return true;
}
