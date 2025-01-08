// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
//
// Add SceneManager By Tomohiro Nozue
// ----------------------------------------------------------------

#include "Game.h"
#include "Renderer.h"
#include "AudioSystem.h"
#include "EffectSystem.h"
#include "PhysWorldEx.h"
#include "PhysBox2D.h"
#include "Actor.h"
#include "UIScreen.h"
#include "HUD.h"
#include "PauseMenu.h"
#include "Font.h"
#include "Skeleton.h"
#include "Animation.h"
#include "PointLightComponent.h"
#include "InputSystem.h"
#include "PrintString.h"
#include <algorithm>
#include <SDL/SDL.h>
#include <SDL/SDL_ttf.h>
#include <fstream>
#include <sstream>
#include <rapidjson/document.h>

Game::Game()
:mRenderer(nullptr)
,mAudioSystem(nullptr)
,mPhysWorldEx(nullptr)
,mGameState(EGameplay)
,mUpdatingActors(false)
,mEffectSystem(nullptr)
,mHUD(nullptr)
,mNowScene(nullptr)
{
}

bool Game::Initialize()
{
	//SDLライブラリの初期化
	if (SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) != 0)
	{
		SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
		return false;
	}

	// 描画の初期化
	mRenderer = new Renderer(this);
	if (!mRenderer->Initialize(1024.0f, 768.0f))
	{
		SDL_Log("Failed to initialize renderer");
		delete mRenderer;
		mRenderer = nullptr;
		return false;
	}

	// オーディオの初期化
	mAudioSystem = new AudioSystem(this);
	if (!mAudioSystem->Initialize())
	{
		SDL_Log("Failed to initialize audio system");
		mAudioSystem->Shutdown();
		delete mAudioSystem;
		mAudioSystem = nullptr;
		return false;
	}

	// エフェクトシステムの初期化
	mEffectSystem = new EffectSystem(this);
	if (!mEffectSystem->Initialize())
	{
		SDL_Log("Failed to initialize audio system");
		mEffectSystem->Shutdown();
		delete mEffectSystem;
		mEffectSystem = nullptr;
		return false;
	}

	// 物理エンジンの初期化
	mPhysWorldEx = new PhysWorldEx(this);
	if (!mPhysWorldEx->Initialize())
	{
		SDL_Log("Failed to initialize bullet system");
		mPhysWorldEx->Shutdown();
		delete mPhysWorldEx;
		mPhysWorldEx = nullptr;
		return false;
	}

	// Box2Dエンジンの初期化
	mPhysBox2D = new PhysBox2D(this);
	if (!mPhysBox2D->Initialize())
	{
		SDL_Log("Failed to initialize bullet system");
		mPhysBox2D->Shutdown();
		delete mPhysBox2D;
		mPhysBox2D = nullptr;
		return false;
	}

	// インプットシステムの初期化
	mInputSystem = new InputSystem();
	if (!mInputSystem->Initialize())
	{
		SDL_Log("Failed to initialize input system");
		return false;
	}

	// TrueTypeフォントAPIの初期化
	if (TTF_Init() != 0)
	{
		SDL_Log("Failed to initialize SDL_ttf");
		return false;
	}
	
	//デフォルトのMesh読み込み
	GetRenderer()->GetMesh("Assets/xyz_arrow_100.gpmesh");
	GetRenderer()->GetMesh("Assets/3dpg_cube.gpmesh");
	GetRenderer()->GetMesh("Assets/3dpg_cylinder.gpmesh");
	GetRenderer()->GetMesh("Assets/3dpg_sphere.gpmesh");
	GetRenderer()->GetMesh("Assets/3dpg_plane.gpmesh");

	// Load English text
	LoadText("Assets/English.gptext");

	return true;
}

void Game::RunLoop()
{
	while (mGameState != EQuit)
	{
		//入力情報更新
		ProcessInput();

		//現在のシーンを更新
		mNowScene->UpdateGame();

		//現在のシーンを後更新
		mNowScene->UpdateAfterGame();

		//現在のシーンを描画
		mNowScene->GenerateOutput();
	}
}

void Game::ProcessInput()
{
	mInputSystem->PrepareForUpdate();

	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		switch (event.type)
		{
		//case SDL_QUIT:
		//	mGameState = EQuit;
		//	break;

		// This fires when a key's initially pressed
		case SDL_KEYDOWN:
			if (!event.key.repeat)
			{
				if (mGameState == EGameplay)
				{
					HandleKeyPress(event.key.keysym.sym);
				}
				else if (!mUIStack.empty())
				{
					mUIStack.back()->HandleKeyPress(event.key.keysym.sym);
				}
			}
			break;
		case SDL_MOUSEBUTTONDOWN:
			if (mGameState == EGameplay)
			{
				HandleKeyPress(event.button.button);
			}
			else if (!mUIStack.empty())
			{
				mUIStack.back()->
					HandleKeyPress(event.button.button);
			}
			break;
		case SDL_MOUSEWHEEL:
			mInputSystem->ProcessEvent(event);
			break;
		default:
			break;
		}
	}

	mInputSystem->Update();
	const InputState& state = mInputSystem->GetState();

	if (!mUIStack.empty())
	{
		mUIStack.back()->ProcessInput(state);
	}
}

void Game::HandleKeyPress(int key)
{
	switch (key)
	{
	case SDLK_ESCAPE:
		// Create pause menu
		new PauseMenu(this);
		break;
	case '-':
	{
		// Reduce master volume
		float volume = mAudioSystem->GetBusVolume("bus:/");
		volume = Math::Max(0.0f, volume - 0.1f);
		mAudioSystem->SetBusVolume("bus:/", volume);
		break;
	}
	case '=':
	{
		// Increase master volume
		float volume = mAudioSystem->GetBusVolume("bus:/");
		volume = Math::Min(1.0f, volume + 0.1f);
		mAudioSystem->SetBusVolume("bus:/", volume);
		break;
	}
	case '1':
	{
		// Load English text
		LoadText("Assets/English.gptext");
		break;
	}
	case '2':
	{
		// Load Russian text
		LoadText("Assets/Japanese.gptext");
		break;
	}
	case SDL_BUTTON_LEFT:
	{
		break;
	}
	default:
		break;
	}
}

void Game::Shutdown()
{
	//デフォルトのMeshデータ削除
	GetRenderer()->UnloadMeshData("Assets/xyz_arrow_100.gpmesh");
	GetRenderer()->UnloadMeshData("Assets/3pg_cube.gpmesh");
	GetRenderer()->UnloadMeshData("Assets/3pg_cylinder.gpmesh");
	GetRenderer()->UnloadMeshData("Assets/3pg_sphere.gpmesh");
	GetRenderer()->UnloadMeshData("Assets/3pg_plane.gpmesh");

	//シーンで使用したリソースの解放
	mNowScene->UnloadData();

	//TrueTypeフォントAPIの後処理
	TTF_Quit();

	//インプットシステムンの後処理
	if (mInputSystem) 
	{
		mInputSystem->Shutdown();
		delete mInputSystem;
	}

	// Box2Dエンジンの後処理
	if (mPhysBox2D)
	{
		mPhysBox2D->Shutdown();
		delete mPhysBox2D;
	}

	//物理エンジンの後処理
	if (mPhysWorldEx)
	{
		mPhysWorldEx->Shutdown();
		delete mPhysWorldEx;
	}

	//エフェクトシステムの後処理
	if (mEffectSystem)
	{
		mEffectSystem->Shutdown();
		delete mEffectSystem;
	}

	//描画の後処理
	if (mRenderer)
	{
		mRenderer->Shutdown();
		delete mRenderer;
	}

	//オーディオシステムの後処理
	if (mAudioSystem)
	{
		mAudioSystem->Shutdown();
		delete mAudioSystem;
	}

	//SDLライブラリの後処理
	SDL_Quit();
}

void Game::AddActor(Actor* actor)
{
	mLayer[actor->GetLayer()].emplace_back(actor);

	// If we're updating actors, need to add to pending
	if (mUpdatingActors)
	{
		mPendingActors.emplace_back(actor);
	}
	else
	{
		mActors.emplace_back(actor);
		mStartActors.emplace_back(actor);
	}
}

void Game::RemoveActor(Actor* actor)
{
	// Is it in actors?
	auto layer = actor->GetLayer();
	auto iter = std::find(mLayer[layer].begin(), mLayer[layer].end(), actor);
	if (iter != mLayer[layer].end())
	{
		// Swap to end of vector and pop off (avoid erase copies)
		std::iter_swap(iter, mLayer[layer].end() - 1);
		mLayer[layer].pop_back();
	}

	// Is it in pending actors?
	iter = std::find(mPendingActors.begin(), mPendingActors.end(), actor);
	if (iter != mPendingActors.end())
	{
		// Swap to end of vector and pop off (avoid erase copies)
		std::iter_swap(iter, mPendingActors.end() - 1);
		mPendingActors.pop_back();
	}

	// Is it in start actors?
	iter = std::find(mStartActors.begin(), mStartActors.end(), actor);
	if (iter != mStartActors.end())
	{
		// Swap to end of vector and pop off (avoid erase copies)
		std::iter_swap(iter, mStartActors.end() - 1);
		mStartActors.pop_back();
	}

	// Is it in actors?
	iter = std::find(mActors.begin(), mActors.end(), actor);
	if (iter != mActors.end())
	{
		// Swap to end of vector and pop off (avoid erase copies)
		std::iter_swap(iter, mActors.end() - 1);
		mActors.pop_back();
	}
}

Actor* Game::FindActor(std::string name) const 
{
	for (auto actor : mActors)
	{
		if (actor->GetName() == name)
		{
			return actor;
		}
	}
	return nullptr;
}

void Game::PushUI(UIScreen* screen)
{
	mUIStack.emplace_back(screen);
}


PrintString* Game::CreatePrintString(void)
{
	return new PrintString(this);
}

void Game::AddPrintString(PrintString* printString)
{
	mPrintStrings.emplace_back(printString);
}

void Game::RemovePrintString(PrintString* printString)
{
	// Is it in actors
	auto iter = std::find(mPrintStrings.begin(), mPrintStrings.end(), printString);
	if (iter != mPrintStrings.end())
	{
		// Swap to end of vector and pop off (avoid erase copies)
		std::iter_swap(iter, mPrintStrings.end() - 1);
		mPrintStrings.pop_back();
	}
}

Font* Game::GetFont(const std::string& fileName)
{
	auto iter = mFonts.find(fileName);
	if (iter != mFonts.end())
	{
		return iter->second;
	}
	else
	{
		Font* font = new Font(this);
		if (font->Load(fileName))
		{
			mFonts.emplace(fileName, font);
		}
		else
		{
			font->Unload();
			delete font;
			font = nullptr;
		}
		return font;
	}
}

void Game::LoadText(const std::string& fileName)
{
	// Clear the existing map, if already loaded
	mText.clear();
	// Try to open the file
	std::ifstream file(fileName);
	if (!file.is_open())
	{
		SDL_Log("Text file %s not found", fileName.c_str());
		return;
	}
	// Read the entire file to a string stream
	std::stringstream fileStream;
	fileStream << file.rdbuf();
	std::string contents = fileStream.str();
	// Open this file in rapidJSON
	rapidjson::StringStream jsonStr(contents.c_str());
	rapidjson::Document doc;
	doc.ParseStream(jsonStr);
	if (!doc.IsObject())
	{
		SDL_Log("Text file %s is not valid JSON", fileName.c_str());
		return;
	}
	// Parse the text map
	const rapidjson::Value& actions = doc["TextMap"];
	for (rapidjson::Value::ConstMemberIterator itr = actions.MemberBegin();
		itr != actions.MemberEnd(); ++itr)
	{
		if (itr->name.IsString() && itr->value.IsString())
		{
			mText.emplace(itr->name.GetString(), 
				itr->value.GetString());
		}
	}
}

const std::string& Game::GetText(const std::string& key)
{
	static std::string errorMsg("**KEY NOT FOUND**");
	// Find this text in the map, if it exists
	auto iter = mText.find(key);
	if (iter != mText.end())
	{
		return iter->second;
	}
	else
	{
		return errorMsg;
	}
}

Skeleton* Game::GetSkeleton(const std::string& fileName)
{
	auto iter = mSkeletons.find(fileName);
	if (iter != mSkeletons.end())
	{
		return iter->second;
	}
	else
	{
		Skeleton* sk = new Skeleton();
		if (sk->Load(fileName))
		{
			mSkeletons.emplace(fileName, sk);
		}
		else
		{
			delete sk;
			sk = nullptr;
		}
		return sk;
	}
}

Animation* Game::GetAnimation(const std::string& fileName)
{
	auto iter = mAnims.find(fileName);
	if (iter != mAnims.end())
	{
		return iter->second;
	}
	else
	{
		Animation* anim = new Animation();
		if (anim->Load(fileName))
		{
			mAnims.emplace(fileName, anim);
		}
		else
		{
			delete anim;
			anim = nullptr;
		}
		return anim;
	}
}

void Game::UnloadSkeletonData(const std::string& fileName)
{
	// Destroy textures
	auto iter = mSkeletons.begin();
	while (iter != mSkeletons.end()) {
		if (iter->first == fileName) {
			delete iter->second;
			iter = mSkeletons.erase(iter);
		}
		else
		{
			iter++;
		}
	}
}
void Game::UnloadAnimationData(const std::string& fileName)
{
	// Destroy textures
	auto iter = mAnims.begin();
	while (iter != mAnims.end()) {
		if (iter->first == fileName) {
			delete iter->second;
			iter = mAnims.erase(iter);
		}
		else
		{
			iter++;
		}
	}
}
