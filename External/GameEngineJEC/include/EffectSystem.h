// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2021 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <Effekseer.h>
#include <EffekseerRendererGL.h>

class EffectSystem
{
public:
	EffectSystem(class Game* game);
	~EffectSystem();

	bool Initialize();
	void Shutdown();
	void UnloadData();
	void UnloadData(const std::string& fileName);

	Effekseer::ManagerRef GetManager() { return(mManager); }
	EffekseerRendererGL::RendererRef GetRenderer() { return(mRenderer); }
	Effekseer::Handle GetEffect(const std::string& fileName);

	void AddEffectComp(class EffectComponent* effect);
	void RemoveEffectComp(class EffectComponent* effect);

	void Draw();

	void SetProjectionMatrix(const class Matrix4& matrix);
	void SetCameraMatrix(const class Matrix4& matrix);

	void SetEffectMatrix(Effekseer::Handle handler, const Effekseer::Matrix43& mat);

private:
	class Game* mGame;
	Effekseer::ManagerRef mManager;
	EffekseerRendererGL::RendererRef mRenderer;

	// Map of effects loaded
	std::unordered_map<std::string, Effekseer::EffectRef> mEffects;

	// All effect components
	std::vector<class EffectComponent*> mEffectComps;

};
