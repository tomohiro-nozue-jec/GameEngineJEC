#include "GameEngineJEC.h"
#include "BarActor.h"
#include "BarComponent.h"

BarActor::BarActor(Game* game, Actor* parent)
	:Actor(game, parent)
{
	auto mc = CreateComponent<MeshComponent>();
	mc->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_cube.gpmesh"));

	SetPosition(Vector3(0.f, 0.f, 50.f));
	SetScale(Vector3(20.f, 100.f, 20.f));

	auto bcc = CreateRootComponent<BoxColliderComponent>();
	bcc->InitCollisionObject(Vector3::Zero, GetScale().x, GetScale().y, GetScale().z);

	//キャラクターコントローラーコンポーネントの生成＆設定
	mCharMoveComp = CreateComponent<CharacterMoveComponentEx>();
	mCharMoveComp->InitCollisionObject();
	mCharMoveComp->SetGravity(Vector3(0, 0, 0.f));
	mCharMoveComp->SetFallSpeed(0.f);
	mCharMoveComp->SetRestitution(1.f);

	/*auto bc = CreateComponent<BarComponent>();*/
}
