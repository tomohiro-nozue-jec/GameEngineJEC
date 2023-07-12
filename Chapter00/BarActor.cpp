#include "GameEngineJEC.h"
#include "BarActor.h"
#include "BarComponent.h"

BarActor::BarActor(Game* game, Actor* parent)
	:Actor(game, parent)
{
	auto mc = CreateComponent<MeshComponent>();
	mc->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_cube.gpmesh"));

	SetPosition(Vector3(0.f, 0.f, 10.f));
	SetScale(Vector3(20.f, 100.f, 20.f));

	//キャラクターコントローラーコンポーネントの生成＆設定
	mCharaCtrlComp = CreateComponent<CharacterControllerComponent>();
	mCharaCtrlComp->InitCollisionObject(Vector3::Zero, GetScale() * 0.5f);
	mCharaCtrlComp->SetGravity(Vector3(0, 0, 0.f));
	mCharaCtrlComp->SetFallSpeed(0.f);
	mCharaCtrlComp->SetRestitution(1.f);

	auto bc = CreateComponent<BarComponent>();
}
