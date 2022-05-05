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
#include "Math.h"
#include "unicode.h"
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


std::string SjistoUTF8(std::string srcSjis) {
	//Unicodeへ変換後の文字列長を得る
	int lenghtUnicode = MultiByteToWideChar(CP_THREAD_ACP, 0, srcSjis.c_str(), (int)srcSjis.size() + 1, NULL, 0);

	//必要な分だけUnicode文字列のバッファを確保
	wchar_t* bufUnicode = new wchar_t[lenghtUnicode];

	//ShiftJISからUnicodeへ変換
	MultiByteToWideChar(CP_THREAD_ACP, 0, srcSjis.c_str(), (int)srcSjis.size() + 1, bufUnicode, lenghtUnicode);

	//UTF8へ変換後の文字列長を得る
	int lengthUTF8 = WideCharToMultiByte(CP_UTF8, 0, bufUnicode, -1, NULL, 0, NULL, NULL);

	//必要な分だけUTF8文字列のバッファを確保
	char* bufUTF8 = new char[lengthUTF8];

	//UnicodeからUTF8へ変換
	WideCharToMultiByte(CP_UTF8, 0, bufUnicode, lenghtUnicode + 1, bufUTF8, lengthUTF8, NULL, NULL);

	std::string strUTF8(bufUTF8);

	delete [] bufUnicode;
	delete [] bufUTF8;

	return strUTF8;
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
		auto utf16 = nodec::unicode::utf8to16<std::u16string>(fileName);
		m = Effekseer::Effect::Create(GetManager(), (char16_t*)utf16.c_str());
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
