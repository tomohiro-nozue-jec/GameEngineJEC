// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// 
// Add SceneManager By Tomohiro Nozue
// ----------------------------------------------------------------

#pragma once
#include <unordered_map>
#include <string>
#include <vector>
#include <memory>
#include "JecMath.h"
#include "SoundEvent.h"
#include <SDL/SDL_types.h>
#include "Scene.h"
#include "Renderer.h"

class Game
{
public:
	Game();
	virtual bool Initialize();
	void RunLoop();
	void Shutdown();

	class Renderer* GetRenderer() const { return mRenderer; }
	class AudioSystem* GetAudioSystem() const { return mAudioSystem; }
	class EffectSystem* GetEffectSystem() const { return mEffectSystem; }
	class PhysWorldEx* GetPhysWorldEx() const { return mPhysWorldEx; }
	class PhysBox2D* GetPhysBox2D() const { return mPhysBox2D; }
	class InputSystem* GetInputSystem() const { return mInputSystem; }

	//ActorClass* SpawnActor(class Actor* parent = nullptr) { return new ActorClass(parent); }
	template<class TActor>
	TActor* SpawnActor(class Actor *parent= nullptr)
	{
		return new TActor(this, parent);
	}
	void AddActor(class Actor* actor);
	void RemoveActor(class Actor* actor);

	const std::unordered_map<std::string, std::vector<Actor*>> &GetLayer() const { return mLayer; }
	const std::vector<class Actor*> &GetActors() const { return mActors; }
	const std::vector<class Actor*> &GetPendingActors() const { return mPendingActors; }
	const std::vector<class Actor*> &GetStartActors() const { return mStartActors; }
	class Actor* FindActor(const std::string name) const;
	bool GetUpdatingActors() const { return mUpdatingActors; }
	void ClearPendingActors() { mPendingActors.clear(); }
	void ClearStartActors() { mStartActors.clear(); }
	
	// Manage UI stack
	std::vector<class UIScreen*>& GetUIStack() { return mUIStack; }
	void PushUI(class UIScreen* screen);

	class PrintString* CreatePrintString(void);
	std::vector<class PrintString*>& GetPrintStrings() { return mPrintStrings; }
	void AddPrintString(class PrintString* printString);
	void RemovePrintString(class PrintString* printString);

	class HUD* GetHUD() { return mHUD; }
	void SetHUD(class HUD* hud) { mHUD = hud; }

	enum GameState
	{
		EGameplay,
		EPaused,
		EQuit
	};
	
	GameState GetState() const { return mGameState; }
	void SetState(GameState state) { mGameState = state; }

	void SetUpdatingActors(bool flag) { mUpdatingActors = flag; }
	void SetScene(std::unique_ptr<Scene> scene) {
		if (mNowScene) {
			mNowScene->UnloadData();
			mNowScene.reset();
		}
		mNowScene = move(scene);
		mNowScene->LoadData();
	}
	void SetTimeDilation(float timeDilation) {
		if (mNowScene) {
			mNowScene->SetTimeDilation(timeDilation);
		}
	}
	float  GetDeltaTime() {
		if (mNowScene) {
			return mNowScene->GetDeltaTime();
		}
		return 0.f;
	}

	class Font* GetFont(const std::string& fileName);

	void LoadText(const std::string& fileName);
	const std::string& GetText(const std::string& key);

	class Skeleton* GetSkeleton(const std::string& fileName);
	class Animation* GetAnimation(const std::string& fileName);
	void UnloadSkeletonData(const std::string& fileName);
	void UnloadAnimationData(const std::string& fileName);

private:
	void ProcessInput();
	void HandleKeyPress(int key);

	// All the actors in the game
	std::vector<class Actor*> mActors;
	// Map for fonts
	std::unordered_map<std::string, class Font*> mFonts;
	// Map of loaded skeletons
	std::unordered_map<std::string, class Skeleton*> mSkeletons;
	// Map of loaded animations
	std::unordered_map<std::string, class Animation*> mAnims;

	// All UI
	std::vector<class UIScreen*> mUIStack;
	std::vector<class PrintString*> mPrintStrings;

	// Map for text localization
	std::unordered_map<std::string, std::string> mText;
	// Any pending actors
	std::vector<class Actor*> mPendingActors;

	// Frist Call Actor::Start();
	std::vector<class Actor*> mStartActors;

	class Renderer* mRenderer;
	class AudioSystem* mAudioSystem;
	class EffectSystem* mEffectSystem;
	class PhysWorldEx* mPhysWorldEx;
	class PhysBox2D* mPhysBox2D;
	class HUD* mHUD;

	class InputSystem* mInputSystem;

	GameState mGameState;
	// Track if we're updating actors right now
	bool mUpdatingActors;

	// Layer
	std::unordered_map<std::string, std::vector<Actor*>> mLayer;

	std::unique_ptr<Scene> mNowScene;
};
