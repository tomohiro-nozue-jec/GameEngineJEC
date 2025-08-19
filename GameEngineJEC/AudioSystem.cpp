// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "AudioSystem.h"
#include <SDL/SDL_log.h>
#include <fmod_studio.hpp>
#include <fmod_errors.h>
#include <vector>

/** @var sNextID
 *  @brief サウンドイベントIDの発番用静的変数
 */
unsigned int AudioSystem::sNextID = 0;

/**
 * @brief AudioSystemのコンストラクタ
 * @param game ゲームインスタンス
 */
AudioSystem::AudioSystem(Game* game)
	: mGame(game)
	, mSystem(nullptr)
	, mLowLevelSystem(nullptr)
{
}

/**
 * @brief AudioSystemのデストラクタ
 */
AudioSystem::~AudioSystem()
{
}

/**
 * @brief FMODシステムの初期化
 * @return 成功時true
 */
bool AudioSystem::Initialize()
{
	FMOD::Debug_Initialize(
		FMOD_DEBUG_LEVEL_ERROR,
		FMOD_DEBUG_MODE_TTY
	);

	FMOD_RESULT result;
	result = FMOD::Studio::System::create(&mSystem);
	if (result != FMOD_OK)
	{
		SDL_Log("Failed to create FMOD system: %s", FMOD_ErrorString(result));
		return false;
	}

	result = mSystem->initialize(
		512,
		FMOD_STUDIO_INIT_NORMAL,
		FMOD_INIT_NORMAL,
		nullptr
	);
	if (result != FMOD_OK)
	{
		SDL_Log("Failed to initialize FMOD system: %s", FMOD_ErrorString(result));
		return false;
	}

	mSystem->getLowLevelSystem(&mLowLevelSystem);

	LoadBank("Assets/Master Bank.strings.bank");
	LoadBank("Assets/Master Bank.bank");

	return true;
}

/**
 * @brief FMODシステムのシャットダウン
 */
void AudioSystem::Shutdown()
{
	UnloadAllBanks();
	if (mSystem)
	{
		mSystem->release();
	}
}

/**
 * @brief バンクファイルのロード
 * @param name バンクファイル名
 */
void AudioSystem::LoadBank(const std::string& name)
{
	if (mBanks.contains(name))
	{
		return;
	}

	FMOD::Studio::Bank* bank = nullptr;
	FMOD_RESULT result = mSystem->loadBankFile(
		name.c_str(),
		FMOD_STUDIO_LOAD_BANK_NORMAL,
		&bank
	);

	constexpr int maxPathLength = 512;
	if (result == FMOD_OK)
	{
		mBanks.emplace(name, bank);
		bank->loadSampleData();
		int numEvents = 0;
		bank->getEventCount(&numEvents);
		if (numEvents > 0)
		{
			std::vector<FMOD::Studio::EventDescription*> events(numEvents);
			bank->getEventList(events.data(), numEvents, &numEvents);
			char eventName[maxPathLength];
			for (int i = 0; i < numEvents; i++)
			{
				auto* e = events[i];
				e->getPath(eventName, maxPathLength, nullptr);
				mEvents.emplace(eventName, e);
			}
		}
		int numBuses = 0;
		bank->getBusCount(&numBuses);
		if (numBuses > 0)
		{
			std::vector<FMOD::Studio::Bus*> buses(numBuses);
			bank->getBusList(buses.data(), numBuses, &numBuses);
			char busName[maxPathLength];
			for (int i = 0; i < numBuses; i++)
			{
				auto* bus = buses[i];
				bus->getPath(busName, maxPathLength, nullptr);
				mBuses.emplace(busName, bus);
			}
		}
	}
}

/**
 * @brief バンクファイルのアンロード
 * @param name バンクファイル名
 */
void AudioSystem::UnloadBank(const std::string& name)
{
	auto iter = mBanks.find(name);
	if (iter == mBanks.end())
	{
		return;
	}

	FMOD::Studio::Bank* bank = iter->second;
	int numEvents = 0;
	bank->getEventCount(&numEvents);
	if (numEvents > 0)
	{
		std::vector<FMOD::Studio::EventDescription*> events(numEvents);
		bank->getEventList(events.data(), numEvents, &numEvents);
		char eventName[512];
		for (int i = 0; i < numEvents; i++)
		{
			auto* e = events[i];
			e->getPath(eventName, 512, nullptr);
			mEvents.erase(eventName);
		}
	}
	int numBuses = 0;
	bank->getBusCount(&numBuses);
	if (numBuses > 0)
	{
		std::vector<FMOD::Studio::Bus*> buses(numBuses);
		bank->getBusList(buses.data(), numBuses, &numBuses);
		char busName[512];
		for (int i = 0; i < numBuses; i++)
		{
			auto* bus = buses[i];
			bus->getPath(busName, 512, nullptr);
			mBuses.erase(busName);
		}
	}

	bank->unloadSampleData();
	bank->unload();
	mBanks.erase(iter);
}

/**
 * @brief 全バンクのアンロード
 */
void AudioSystem::UnloadAllBanks()
{
	for (auto& [_, bank] : mBanks)
	{
		bank->unloadSampleData();
		bank->unload();
	}
	mBanks.clear();
	mEvents.clear();
}

/**
 * @brief サウンドイベントの再生
 * @param name イベント名
 * @return SoundEvent
 */
SoundEvent AudioSystem::PlayEvent(const std::string& name)
{
	unsigned int retID = 0;
	auto iter = mEvents.find(name);
	if (iter != mEvents.end())
	{
		FMOD::Studio::EventInstance* event = nullptr;
		iter->second->createInstance(&event);
		if (event)
		{
			event->start();
			sNextID++;
			retID = sNextID;
			mEventInstances.emplace(retID, event);
		}
	}
	return SoundEvent(this, retID);
}

/**
 * @brief サウンドシステムの更新
 * @param deltaTime 経過時間
 */
void AudioSystem::Update(float deltaTime)
{
	std::vector<unsigned int> done;
	for (auto& [id, e] : mEventInstances)
	{
		FMOD_STUDIO_PLAYBACK_STATE state;
		e->getPlaybackState(&state);
		if (state == FMOD_STUDIO_PLAYBACK_STOPPED)
		{
			e->release();
			done.emplace_back(id);
		}
	}
	for (auto id : done)
	{
		mEventInstances.erase(id);
	}
	mSystem->update();
}

namespace
{
	/**
	 * @brief Vector3をFMOD_VECTORへ変換
	 * @param in 入力ベクトル
	 * @return FMOD_VECTOR
	 */
	FMOD_VECTOR VecToFMOD(const Vector3& in)
	{
		FMOD_VECTOR v;
		v.x = in.y;
		v.y = in.z;
		v.z = in.x;
		return v;
	}
}

/**
 * @brief リスナー情報の設定
 * @param viewMatrix ビュー行列
 */
void AudioSystem::SetListener(const Matrix4& viewMatrix)
{
	Matrix4 invView = viewMatrix;
	invView.Invert();
	FMOD_3D_ATTRIBUTES listener;
	listener.position = VecToFMOD(invView.GetTranslation());
	listener.forward = VecToFMOD(invView.GetZAxis());
	listener.up = VecToFMOD(invView.GetYAxis());
	listener.velocity = {0.0f, 0.0f, 0.0f};
	mSystem->setListenerAttributes(0, &listener);
}

/**
 * @brief バスの音量取得
 * @param name バス名
 * @return 音量
 */
float AudioSystem::GetBusVolume(const std::string& name) const
{
	float retVal = 0.0f;
	const auto iter = mBuses.find(name);
	if (iter != mBuses.end())
	{
		iter->second->getVolume(&retVal);
	}
	return retVal;
}

/**
 * @brief バスの一時停止状態取得
 * @param name バス名
 * @return 一時停止中ならtrue
 */
bool AudioSystem::GetBusPaused(const std::string & name) const
{
	bool retVal = false;
	const auto iter = mBuses.find(name);
	if (iter != mBuses.end())
	{
		iter->second->getPaused(&retVal);
	}
	return retVal;
}

/**
 * @brief バスの音量設定
 * @param name バス名
 * @param volume 音量
 */
void AudioSystem::SetBusVolume(const std::string& name, float volume)
{
	auto iter = mBuses.find(name);
	if (iter != mBuses.end())
	{
		iter->second->setVolume(volume);
	}
}

/**
 * @brief バスの一時停止設定
 * @param name バス名
 * @param pause 一時停止する場合true
 */
void AudioSystem::SetBusPaused(const std::string & name, bool pause)
{
	auto iter = mBuses.find(name);
	if (iter != mBuses.end())
	{
		iter->second->setPaused(pause);
	}
}

/**
 * @brief イベントインスタンス取得
 * @param id イベントID
 * @return FMOD::Studio::EventInstance*
 */
FMOD::Studio::EventInstance* AudioSystem::GetEventInstance(unsigned int id)
{
	FMOD::Studio::EventInstance* event = nullptr;
	auto iter = mEventInstances.find(id);
	if (iter != mEventInstances.end())
	{
		event = iter->second;
	}
	return event;
}
