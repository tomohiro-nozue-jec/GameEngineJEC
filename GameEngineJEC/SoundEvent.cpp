// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
//
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "SoundEvent.h"
#include "AudioSystem.h"
#include <fmod_studio.hpp>

/**
 * @file SoundEvent.cpp
 * @brief サウンドイベント制御クラスの実装
 */

/**
 * @brief サウンドイベントのコンストラクタ
 * @param system オーディオシステム
 * @param id イベントID
 */
SoundEvent::SoundEvent(class AudioSystem* system, unsigned int id)
	: mSystem(system)
	, mID(id)
{
}

/**
 * @brief デフォルトコンストラクタ
 */
SoundEvent::SoundEvent()
	: mSystem(nullptr)
	, mID(0)
{
}

/**
 * @brief イベントが有効か判定
 * @return 有効ならtrue
 */
bool SoundEvent::IsValid()
{
	return (mSystem && mSystem->GetEventInstance(mID) != nullptr);
}

/**
 * @brief イベントをリスタート
 */
void SoundEvent::Restart()
{
	auto event = mSystem ? mSystem->GetEventInstance(mID) : nullptr;
	if (event)
	{
		event->start();
	}
}

/**
 * @brief イベントを停止
 * @param allowFadeOut フェードアウトを許可するか
 */
void SoundEvent::Stop(bool allowFadeOut /* true */)
{
	auto event = mSystem ? mSystem->GetEventInstance(mID) : nullptr;
	if (event)
	{
		FMOD_STUDIO_STOP_MODE mode = allowFadeOut ?
			FMOD_STUDIO_STOP_ALLOWFADEOUT :
			FMOD_STUDIO_STOP_IMMEDIATE;
		event->stop(mode);
	}
}

/**
 * @brief 一時停止/再開
 * @param pause 一時停止するか
 */
void SoundEvent::SetPaused(bool pause)
{
	auto event = mSystem ? mSystem->GetEventInstance(mID) : nullptr;
	if (event)
	{
		event->setPaused(pause);
	}
}

/**
 * @brief ボリューム設定
 * @param value ボリューム値
 */
void SoundEvent::SetVolume(float value)
{
	auto event = mSystem ? mSystem->GetEventInstance(mID) : nullptr;
	if (event)
	{
		event->setVolume(value);
	}
}

/**
 * @brief ピッチ設定
 * @param value ピッチ値
 */
void SoundEvent::SetPitch(float value)
{
	auto event = mSystem ? mSystem->GetEventInstance(mID) : nullptr;
	if (event)
	{
		event->setPitch(value);
	}
}

/**
 * @brief パラメータ設定
 * @param name パラメータ名
 * @param value 値
 */
void SoundEvent::SetParameter(const std::string& name, float value)
{
	auto event = mSystem ? mSystem->GetEventInstance(mID) : nullptr;
	if (event)
	{
		event->setParameterValue(name.c_str(), value);
	}
}

/**
 * @brief 一時停止状態取得
 * @return 一時停止中ならtrue
 */
bool SoundEvent::GetPaused() const
{
	bool retVal = false;
	auto event = mSystem ? mSystem->GetEventInstance(mID) : nullptr;
	if (event)
	{
		event->getPaused(&retVal);
	}
	return retVal;
}

/**
 * @brief ボリューム取得
 * @return ボリューム値
 */
float SoundEvent::GetVolume() const
{
	float retVal = 0.0f;
	auto event = mSystem ? mSystem->GetEventInstance(mID) : nullptr;
	if (event)
	{
		event->getVolume(&retVal);
	}
	return retVal;
}

/**
 * @brief ピッチ取得
 * @return ピッチ値
 */
float SoundEvent::GetPitch() const
{
	float retVal = 0.0f;
	auto event = mSystem ? mSystem->GetEventInstance(mID) : nullptr;
	if (event)
	{
		event->getPitch(&retVal);
	}
	return retVal;
}

/**
 * @brief パラメータ取得
 * @param name パラメータ名
 * @return パラメータ値
 */
float SoundEvent::GetParameter(const std::string& name)
{
	float retVal = 0.0f;
	auto event = mSystem ? mSystem->GetEventInstance(mID) : nullptr;
	if (event)
	{
		event->getParameterValue(name.c_str(), &retVal);
	}
	return retVal;
}

/**
 * @brief 3Dイベントか判定
 * @return 3Dイベントならtrue
 */
bool SoundEvent::Is3D() const
{
	bool retVal = false;
	auto event = mSystem ? mSystem->GetEventInstance(mID) : nullptr;
	if (event)
	{
		FMOD::Studio::EventDescription* ed = nullptr;
		event->getDescription(&ed);
		if (ed)
		{
			ed->is3D(&retVal);
		}
	}
	return retVal;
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
		// Convert from our coordinates (+x forward, +y right, +z up)
		// to FMOD (+z forward, +x right, +y up)
		FMOD_VECTOR v;
		v.x = in.y;
		v.y = in.z;
		v.z = in.x;
		return v;
	}
}

/**
 * @brief 3D属性を設定
 * @param worldTrans ワールド変換行列
 */
void SoundEvent::Set3DAttributes(const Matrix4& worldTrans)
{
	auto event = mSystem ? mSystem->GetEventInstance(mID) : nullptr;
	if (event)
	{
		FMOD_3D_ATTRIBUTES attr;
		// Set position, forward, up
		attr.position = VecToFMOD(worldTrans.GetTranslation());
		// In world transform, first row is forward
		attr.forward = VecToFMOD(worldTrans.GetXAxis());
		// Third row is up
		attr.up = VecToFMOD(worldTrans.GetZAxis());
		// Set velocity to zero (fix if using Doppler effect)
		attr.velocity = { 0.0f, 0.0f, 0.0f };
		event->set3DAttributes(&attr);
	}
}
