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
#include "PrintString.h"


Scene::Scene(Game* game)
	:mGame(game)
	,mDeltaTime(0.05f)
	,mTimeDilation(1.f)
	,mDebugPrint(nullptr)
{
	mTicksCount = SDL_GetTicks();
}

Scene::~Scene()
{
}

void Scene::LoadData()
{
	mDebugPrint = mGame->CreatePrintString();
}

void Scene::UpdateGame()
{
	// Compute delta time
	// Wait until 16ms has elapsed since last frame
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
		mGame->SetUpdatingActors(true);
		if (mGame->GetPhysBox2D()) {
			mGame->GetPhysBox2D()->Update(mDeltaTime);
		}
		mGame->SetUpdatingActors(false);

		mGame->SetUpdatingActors(true);
		if (mGame->GetPhysWorldEx()) {
			mGame->GetPhysWorldEx()->Update(mDeltaTime);
		}
		mGame->SetUpdatingActors(false);

		// Start all actors
		mGame->SetUpdatingActors(true);
		for (auto actor : mGame->GetStartActors())
		{
			actor->Start();
		}
		mGame->ClearStartActors();
		mGame->SetUpdatingActors(false);

		mGame->SetUpdatingActors(true);
		for (auto actor : mGame->GetActors())
		{
			actor->ProcessInput();
		}
		mGame->SetUpdatingActors(false);

		// Update all actors
		mGame->SetUpdatingActors(true);
		for (auto actor : mGame->GetActors())
		{
			actor->Update(mDeltaTime);
		}
		mGame->SetUpdatingActors(false);

		// Move any pending actors to mActors
		for (auto pending : mGame->GetPendingActors())
		{
			pending->ComputeWorldTransform();
			mGame->AddActor(pending);
		}
		mGame->ClearPendingActors();

		// Add any dead actors to a temp vector
		std::vector<Actor*> deadActors;
		for (auto actor : mGame->GetActors())
		{
			if (actor->GetState() == Actor::EDead)
			{
				deadActors.emplace_back(actor);
			}
		}

		// Delete dead actors (which removes them from mActors)
		for (auto actor : deadActors)
		{
			delete actor;
		}

		// Update effect system
		if (mGame->GetEffectSystem()) {
			mGame->GetEffectSystem()->GetManager()->Update(mDeltaTime * 60.f);
		}
	}

	// Update UI screens
	for (auto ui : mGame->GetUIStack())
	{
		if (ui->GetState() == UIScreen::EActive)
		{
			ui->Update(mDeltaTime);
		}
	}

	// Delete any UIScreens that are closed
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


	//Debug Print
	{
		int countActor = 0;
		int countComponent = 0;

		countActor = (int)(mGame)->GetActors().size();

		countComponent = 0;
		{
			for (auto actor : mGame->GetActors())
			{
				countComponent += (int)(actor->GetComponents().size());
			}
		}

		char buffer[255];
		sprintf_s(buffer, 255, "Actor: % 4d Component: % 4d", countActor, countComponent);
		mDebugPrint->SetString(buffer, Vector2(0.f, 0.f), Color::Red, 32);
	}

}

void Scene::UpdateAfterGame()
{
	if (mGame->GetState() == Game::EGameplay)
	{
		mGame->SetUpdatingActors(true);
		for (auto actor : mGame->GetActors())
		{
			//まだ未実装、あとで対応。。。
			actor->UpdateAfter(mDeltaTime);
		}
		mGame->SetUpdatingActors(false);

		// Update audio system
		mGame->GetAudioSystem()->Update(mDeltaTime);
	}
}


void Scene::UnloadData()
{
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

	// Delete actors
	// Because ~Actor calls RemoveActor, have to use a different style loop
	while (!mGame->GetActors().empty())
	{
		delete mGame->GetActors().back();
	}

	// Clear the UI stack
	while (!mGame->GetUIStack().empty())
	{
		delete mGame->GetUIStack().back();
		mGame->GetUIStack().pop_back();
	}

	// Clear PrintStrings
	while (!mGame->GetPrintStrings().empty())
	{
		delete mGame->GetPrintStrings().back();
	}

}

void Scene::GenerateOutput()
{
	mGame->GetRenderer()->Draw();
}
