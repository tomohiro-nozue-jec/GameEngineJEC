// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "EffectSystem.h"
#include <SDL/SDL_log.h>
#include <vector>
#include "JecMath.h"
#include "Game.h"
#include "EffectComponent.h"


EffectSystem::EffectSystem(Game* game)
	:mGame(game)
	, mManager(nullptr)
	, mRenderer(nullptr)
{
}

EffectSystem::~EffectSystem()
{
}

bool EffectSystem::Initialize()
{
	// Create a renderer of effects
	// エフェクトのレンダラーの作成
	mRenderer = EffekseerRendererGL::Renderer::Create(8000, EffekseerRendererGL::OpenGLDeviceType::OpenGL3);

	// Create a manager of effects
	// エフェクトのマネージャーの作成
	mManager = Effekseer::Manager::Create(8000);

	//左手系の設定
	mManager->SetCoordinateSystem(Effekseer::CoordinateSystem::LH);

	// Sprcify rendering modules
	// 描画モジュールの設
	mManager->SetSpriteRenderer(mRenderer->CreateSpriteRenderer());
	mManager->SetRibbonRenderer(mRenderer->CreateRibbonRenderer());
	mManager->SetRingRenderer(mRenderer->CreateRingRenderer());
	mManager->SetTrackRenderer(mRenderer->CreateTrackRenderer());
	mManager->SetModelRenderer(mRenderer->CreateModelRenderer());

	// Specify a texture, model, curve and material loader
	// It can be extended by yourself. It is loaded from a file on now.
	// テクスチャ、モデル、カーブ、マテリアルローダーの設定する。
	// ユーザーが独自で拡張できる。現在はファイルから読み込んでいる。
	mManager->SetTextureLoader(mRenderer->CreateTextureLoader());
	mManager->SetModelLoader(mRenderer->CreateModelLoader());
	mManager->SetMaterialLoader(mRenderer->CreateMaterialLoader());
	mManager->SetCurveLoader(Effekseer::MakeRefPtr<Effekseer::CurveLoader>());

	return true;
}

void EffectSystem::Shutdown()
{
	// マネージャーの破棄
	mManager.Reset();

	// レンダラーの破棄
	mRenderer.Reset();
}

void EffectSystem::UnloadData()
{
	// Destroy meshes
	for (auto iter = mEffects.begin(); iter != mEffects.end(); iter++) {
		iter->second->UnloadResources();
	}
	mEffects.clear();
}

void EffectSystem::UnloadData(const std::string& fileName)
{
	// Destroy textures
	auto iter = mEffects.begin();
	while (iter != mEffects.end()) {
		if (iter->first == fileName) {
			iter->second->UnloadResources();
			iter = mEffects.erase(iter);
		}
		else
		{
			iter++;
		}
	}
}


void EffectSystem::Draw()
{
	mRenderer->BeginRendering();
	mManager->Draw();
	mRenderer->EndRendering();
}

void EffectSystem::SetProjectionMatrix(const Matrix4& matrix) {
	Effekseer::Matrix44 projMat;
	for (int row = 0; row < 4; row++) {
		for (int col = 0; col < 4; col++) {
			projMat.Values[row][col] = matrix.mat[row][col];
		}
	}
	mRenderer->SetProjectionMatrix(projMat);
}

void EffectSystem::SetCameraMatrix(const class Matrix4& matrix) {
	Effekseer::Matrix44 viewMat;
	for (int row = 0; row < 4; row++) {
		for (int col = 0; col < 4; col++) {
			viewMat.Values[row][col] = matrix.mat[row][col];
		}
	}
	mRenderer->SetCameraMatrix(viewMat);
}

inline int32_t ConvertUtf8ToUtf16(char16_t* dst, int32_t dst_size, const char* src)
{
	int32_t i, code = 0;
	int8_t c0, c1, c2 = 0;
	int8_t* srci = reinterpret_cast<int8_t*>(const_cast<char*>(src));
	if (dst_size == 0)
		return 0;

	dst_size -= 1;

	for (i = 0; i < dst_size; i++)
	{
		uint16_t wc;

		c0 = *srci;
		srci++;
		if (c0 == '\0')
		{
			break;
		}
		// convert UTF8 to UTF16
		code = (uint8_t)c0 >> 4;
		if (code <= 7)
		{
			// 8bit character
			wc = c0;
		}
		else if (code >= 12 && code <= 13)
		{
			// 16bit  character
			c1 = *srci;
			srci++;
			wc = ((c0 & 0x1F) << 6) | (c1 & 0x3F);
		}
		else if (code == 14)
		{
			// 24bit character
			c1 = *srci;
			srci++;
			c2 = *srci;
			srci++;
			wc = ((c0 & 0x0F) << 12) | ((c1 & 0x3F) << 6) | (c2 & 0x3F);
		}
		else
		{
			continue;
		}
		dst[i] = wc;
	}
	dst[i] = 0;
	return i;
}

Effekseer::Handle EffectSystem::GetEffect(const std::string& fileName)
{
	Effekseer::EffectRef m = nullptr;
	auto iter = mEffects.find(fileName);
	if (iter != mEffects.end())
	{
		m = iter->second;
	}
	else
	{
		char16_t utf16[512];
		ConvertUtf8ToUtf16(utf16, 512, fileName.c_str());
		m = Effekseer::Effect::Create(GetManager(), utf16);
		if (m != nullptr)
		{
			mEffects.emplace(fileName, m);
		}
	}
	auto handler = GetManager()->Play(m, 0, 0, 0);
	return handler;
}

void EffectSystem::AddEffectComp(EffectComponent* effect)
{
	mEffectComps.emplace_back(effect);
}

void EffectSystem::RemoveEffectComp(EffectComponent* effect)
{
	if (mManager->Exists(effect->GetEffect()))
	{
		mManager->StopEffect(effect->GetEffect());
	}

	auto iter = std::find(mEffectComps.begin(), mEffectComps.end(), effect);
	mEffectComps.erase(iter);
}

void EffectSystem::SetEffectMatrix(Effekseer::Handle handler, const Effekseer::Matrix43& mat) {
	mGame->GetEffectSystem()->GetManager()->SetMatrix(handler, mat);
};
