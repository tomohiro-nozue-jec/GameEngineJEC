// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Scene.h"
#include "Game.h"
#include "Actor.h"
#include "UIScreen.h"
#include "PrintString.h"
#include "Renderer.h"
#include "EffectSystem.h"
#include <Effekseer.h>
#include "AudioSystem.h"
#include "PhysWorldEx.h"
#include "PhysBox2D.h"
#include <SDL/SDL.h>
#include <SDL/SDL_ttf.h>

/**
 * @file Scene.cpp
 * @brief シーン基底クラスの実装
 */

/**
 * @brief Sceneのコンストラクタ
 * @param game ゲームインスタンス
 */
Scene::Scene(Game* game)
	: mGame(game)
	, mDeltaTime(0.05f)
	, mTimeDilation(1.f)
	, mDebugPrint(nullptr)
{
	mTicksCount = SDL_GetTicks();
}

/**
 * @brief Sceneのデストラクタ
 */
Scene::~Scene()
{
}

/**
 * @brief シーンデータのロード
 */
void Scene::LoadData()
{
	mDebugPrint = mGame->CreatePrintString();
}

/**
 * @brief ゲームロジックの更新
 */
void Scene::UpdateGame()
{
	// 経過時間を計算（16ms経過まで待機）
	while (!SDL_TICKS_PASSED(SDL_GetTicks(), mTicksCount + 16))
		;

	mDeltaTime = (SDL_GetTicks() - mTicksCount) / 1000.0f * mTimeDilation;
	if (mDeltaTime > 0.05f)
	{
		mDeltaTime = 0.05f;
	}
	mTicksCount = SDL_GetTicks();

	if (mGame->GetState() == Game::EGameplay)
	{
		// 物理エンジン2Dの更新
		mGame->SetUpdatingActors(true);
		if (mGame->GetPhysBox2D()) {
			mGame->GetPhysBox2D()->Update(mDeltaTime);
		}
		mGame->SetUpdatingActors(false);

		// 物理エンジン3Dの更新
		mGame->SetUpdatingActors(true);
		if (mGame->GetPhysWorldEx()) {
			mGame->GetPhysWorldEx()->Update(mDeltaTime);
		}
		mGame->SetUpdatingActors(false);

		// Start待ちアクターのStart実行
		mGame->SetUpdatingActors(true);
		for (auto actor : mGame->GetStartActors())
		{
			actor->Start();
		}
		mGame->ClearStartActors();
		mGame->SetUpdatingActors(false);

		// 入力処理
		mGame->SetUpdatingActors(true);
		for (auto actor : mGame->GetActors())
		{
			actor->ProcessInput();
		}
		mGame->SetUpdatingActors(false);

		// アクター更新
		mGame->SetUpdatingActors(true);
		for (auto actor : mGame->GetActors())
		{
			actor->Update(mDeltaTime);
		}
		mGame->SetUpdatingActors(false);

		// 保留中アクターを追加
		for (auto pending : mGame->GetPendingActors())
		{
			pending->ComputeWorldTransform();
			mGame->AddActor(pending);
		}
		mGame->ClearPendingActors();

		// 死亡アクターを収集
		std::vector<Actor*> deadActors;
		for (auto actor : mGame->GetActors())
		{
			if (actor->GetState() == Actor::EDead)
			{
				deadActors.emplace_back(actor);
			}
		}

		// 死亡アクターを削除
		for (auto actor : deadActors)
		{
			delete actor;
		}

		// エフェクトシステム更新
		if (mGame->GetEffectSystem()) {
			mGame->GetEffectSystem()->GetManager()->Update(mDeltaTime * 60.f);
		}
	}

	// UIスクリーン更新
	for (auto ui : mGame->GetUIStack())
	{
		if (ui->GetState() == UIScreen::EActive)
		{
			ui->Update(mDeltaTime);
		}
	}

	// 閉じたUIスクリーンを削除
	auto iter = mGame->GetUIStack().begin();
	while (iter != mGame->GetUIStack().end())
	{
		if ((*iter)->GetState() == UIScreen::EClosing)
		{
			delete* iter;
			iter = mGame->GetUIStack().erase(iter);
		}
		else
		{
			++iter;
		}
	}

	// デバッグ用アクター・コンポーネント数表示
	{
		int countActor = static_cast<int>(mGame->GetActors().size());
		int countComponent = 0;
		for (auto actor : mGame->GetActors())
		{
			countComponent += static_cast<int>(actor->GetComponents().size());
		}

		char buffer[255];
		sprintf_s(buffer, 255, "Actor: % 4d Component: % 4d", countActor, countComponent);
		mDebugPrint->SetString(buffer, Vector2(0.f, 0.f), Color::Red, 32);
	}
}

/**
 * @brief ゲームロジック更新後の処理
 */
void Scene::UpdateAfterGame()
{
	if (mGame->GetState() == Game::EGameplay)
	{
		mGame->SetUpdatingActors(true);
		for (auto actor : mGame->GetActors())
		{
			// 追加の後処理（未実装部分あり）
			actor->UpdateAfter(mDeltaTime);
		}
		mGame->SetUpdatingActors(false);

		// オーディオシステム更新
		mGame->GetAudioSystem()->Update(mDeltaTime);
	}
}

/**
 * @brief シーンデータのアンロード
 */
void Scene::UnloadData()
{
	// Start待ちアクターのStart実行（物理エンジン初期化のため）
	// ここで再度Actor::Start()を実行していないと、
	// シーン切り替え時に物理エンジンのところでエラーがおきる
	// ※原因はRigidBodyComponent::Start()で物理関連の初期化をしているから。
	mGame->SetUpdatingActors(true);
	for (auto actor : mGame->GetStartActors())
	{
		actor->Start();
	}
	mGame->ClearStartActors();
	mGame->SetUpdatingActors(false);

	// アクター削除
	while (!mGame->GetActors().empty())
	{
		delete mGame->GetActors().back();
	}

	// UIスタッククリア
	while (!mGame->GetUIStack().empty())
	{
		delete mGame->GetUIStack().back();
		mGame->GetUIStack().pop_back();
	}

	// PrintStringクリア
	while (!mGame->GetPrintStrings().empty())
	{
		delete mGame->GetPrintStrings().back();
	}
}

/**
 * @brief 出力生成
 */
void Scene::GenerateOutput()
{
	mGame->GetRenderer()->Draw();
}
