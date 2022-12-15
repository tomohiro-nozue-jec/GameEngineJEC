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
#include <SDL/SDL.h>
#include <SDL/SDL_ttf.h>


Scene::Scene(Game* game)
	:mGame(game)
	,mDeltaTime(0)
{
	mTicksCount = SDL_GetTicks();
}

void Scene::ProcessInput(const struct InputState& state)
{
}

void Scene::UpdatePreGame()
{

	if (mGame->GetState() == Game::EGameplay)
	{
		// Update all actors
		mGame->SetUpdatingActors(true);
		for (auto actor : mGame->GetActors())
		{
			actor->UpdatePre(mDeltaTime);
		}
		mGame->SetUpdatingActors(false);
	}
}

void Scene::UpdateGame()
{
	// Compute delta time
	// Wait until 16ms has elapsed since last frame
	while (!SDL_TICKS_PASSED(SDL_GetTicks(), mTicksCount + 16))
		;

	mDeltaTime = (SDL_GetTicks() - mTicksCount) / 1000.0f;
	if (mDeltaTime > 0.05f)
	{
		mDeltaTime = 0.05f;
	}
	mTicksCount = SDL_GetTicks();

	if (mGame->GetState() == Game::EGameplay)
	{

		if (mGame->GetPhysWorldEx()) {
			mGame->GetPhysWorldEx()->Update(mDeltaTime);
		}

		// Start all actors
		for (auto actor : mGame->GetStartActors())
		{
			actor->Start();
		}
		mGame->GetStartActors().clear();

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
			mGame->GetActors().emplace_back(pending);
			mGame->GetStartActors().emplace_back(pending);
		}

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

void Scene::LoadData()
{
}

void Scene::UnloadData()
{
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

	while (!mGame->GetPrintStrings().empty())
	{
		delete mGame->GetPrintStrings().back();
	}

}

void Scene::GenerateOutput()
{
	mGame->GetRenderer()->Draw();
}
