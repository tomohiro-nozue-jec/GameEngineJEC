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


// 独自フォーマットのメッシュデータの配列
const float meshData[] = {1.f,2.f};

// ナビメッシュを作成する関数
dtNavMesh* CreateNavMesh(float cellSize, float cellHeight, float agentHeight, float agentRadius, float agentMaxClimb)
{
    // Recastの内部データ構造を作成
    rcConfig cfg;
    memset(&cfg, 0, sizeof(cfg));

    // ナビメッシュを作成するために必要なパラメータを設定
    cfg.cs = cellSize;
    cfg.ch = cellHeight;
    cfg.walkableHeight = agentHeight;
    cfg.walkableRadius = agentRadius;
    cfg.walkableClimb = agentMaxClimb;

    // コンテキストを作成
    rcContext ctx;
    rcCalcGridSize(cfg.bmin, cfg.bmax, cfg.cs, &cfg.width, &cfg.height);
    rcHeightfield* solid = rcAllocHeightfield();

    // 独自フォーマットのメッシュデータをRecastの内部データ構造に変換
    rcCreateHeightfield(&ctx, *solid, cfg.width, cfg.height, cfg.bmin, cfg.bmax, cfg.cs, cfg.ch);
    //rcRasterizeTriangles(&ctx, meshData, cfg.width, cfg.height, cfg.bmin, cfg.bmax, cfg.cs, cfg.ch, cfg.walkableClimb);

    // ナビメッシュを作成
    dtNavMesh* navMesh = dtAllocNavMesh();

    // ナビメッシュを作成
    dtNavMeshCreateParams params;
    params.cs = cfg.cs;
    params.ch = cfg.ch;
    params.walkableHeight = cfg.walkableHeight;
    params.walkableRadius = cfg.walkableRadius;
    params.walkableClimb = cfg.walkableClimb;
    unsigned char* outData;
    int outDataSize;
    dtCreateNavMeshData(&params, &outData, &outDataSize);

    // 作成したナビメッシュを返す
    return navMesh;
}

GameMain::GameMain():Game()
{
}

bool GameMain::Initialize()
{
	Game::Initialize();

	SetScene(std::make_unique<GameScene>(this));

	{
        dtNavMesh* navMesh = CreateNavMesh(1.0f, 2.0f, 3.0f, 4.0f, 5.0f);
	}

	return true;
}
