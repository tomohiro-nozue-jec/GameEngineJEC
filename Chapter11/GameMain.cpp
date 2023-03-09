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
#include <cstdio>

// objファイルを読み込む関数
bool readObjFile(const char* path, std::vector<float>& verts, std::vector<int>& tris)
{
    FILE* fp = fopen(path, "r");
    if (!fp)
        return false;

    char buf[512];
    while (fgets(buf, 512, fp))
    {
        if (buf[0] == 'v' && buf[1] == ' ')
        {
            // 頂点を追加
            float x, y, z;
            sscanf(buf, "v %f %f %f", &x, &y, &z);
            verts.push_back(x);
            verts.push_back(y);
            verts.push_back(z);
        }
        else if (buf[0] == 'f' && buf[1] == ' ')
        {
            // 三角形を追加
            int a, b, c;
            sscanf(buf, "f %d %d %d", &a, &b, &c);
            tris.push_back(a - 1);
            tris.push_back(b - 1);
            tris.push_back(c - 1);
        }
    }
    fclose(fp);
    return true;
}

GameMain::GameMain():Game()
{
}

bool GameMain::Initialize()
{
	Game::Initialize();

	SetScene(std::make_unique<GameScene>(this));

	{
        // objファイルの読み込み
        std::vector<float> verts;
        std::vector<int> tris;
        if (!readObjFile("sample.obj", verts, tris))
        {
            printf("Failed to read obj file\n");
            return 1;
        }

        // Recastの初期化
        rcConfig cfg;
        memset(&cfg, 0, sizeof(cfg));
        cfg.cs = 0.3f;
        cfg.ch = 0.2f;
        cfg.walkableSlopeAngle = 50.0f;
        cfg.walkableHeight = 2;
        cfg.walkableClimb = 0.9f;
        cfg.walkableRadius = 0.6f;
        cfg.maxEdgeLen = 12.0f;
        cfg.maxSimplificationError = 1.3f;
        cfg.minRegionArea = 8;
        cfg.mergeRegionArea = 20;
        cfg.maxVertsPerPoly = 6;
        cfg.detailSampleDist = 6.0f;
        cfg.detailSampleMaxError = 1.0f;
        rcContext ctx(false);

        // ナビメッシュ生成用にデータを整形
        rcHeightfield* solid = rcAllocHeightfield();
        if (!rcCreateHeightfield(&ctx, *solid, cfg.width, cfg.height, cfg.bmin, cfg.bmax, cfg.cs, cfg.ch))
        {
            printf("Failed to create heightfield\n");
            return 1;
        }

        // スカイスカルプト生成
        rcCompactHeightfield* chf = rcAllocCompactHeightfield();
        if (!rcBuildCompactHeightfield(&ctx, cfg.walkableHeight, cfg.walkableClimb, *solid, *chf))
        {
            printf("Failed to create compact data\n");
            return 1;
        }

        // 洞窟抽出
        rcContourSet* cset = rcAllocContourSet();
        if (!rcBuildContours(&ctx, *chf, cfg.maxSimplificationError, cfg.maxEdgeLen, *cset))
        {
            printf("Failed to create contour data\n");
            return 1;
        }

        // ナビメッシュ生成
        dtNavMeshCreateParams params;
        memset(&params, 0, sizeof(params));
        //params.verts = cset->verts;
        //params.vertCount = cset->nverts;
        //params.polys = cset->polys;
        //params.polyAreas = cset->areas;
        //params.polyFlags = cset->flags;
        //params.polyCount = cset->npolys;
        //params.nvp = cset->nvp;
        //params.detailMeshes = cset->detailMeshes;
        //params.detailVerts = cset->detailVerts;
        //params.detailVertsCount = cset->ndetailVerts;
        //params.detailTris = cset->detailTris;
        //params.detailTriCount = cset->ndetailTris;
        params.offMeshConVerts = 0;
        params.offMeshConRad = 0;
        params.offMeshConDir = 0;
        params.offMeshConAreas = 0;
        params.offMeshConFlags = 0;
        params.offMeshConUserID = 0;
        params.offMeshConCount = 0;
        params.walkableHeight = cfg.walkableHeight;
        params.walkableRadius = cfg.walkableRadius;
        params.walkableClimb = cfg.walkableClimb;
        params.bmin[0] = cset->bmin[0];
        params.bmin[1] = cset->bmin[1];
        params.bmin[2] = cset->bmin[2];
        params.bmax[0] = cset->bmax[0];
        params.bmax[1] = cset->bmax[1];
        params.bmax[2] = cset->bmax[2];
        params.cs = cfg.cs;
        params.ch = cfg.ch;
        params.buildBvTree = true;

        //dtNavMesh* dmesh = dtAllocNavMesh();
        //if (!dtCreateNavMeshData(&params, dmesh, DT_TILE_FREE_DATA))
        //{
        //    printf("Failed to create navmesh data\n");
        //    return 1;
        //}

        // 後始末
        //dtFreeNavMesh(dmesh);
        //delete[] navData;
        rcFreeHeightField(solid);
        rcFreeCompactHeightfield(chf);
        rcFreeContourSet(cset);
    }

	return true;
}
