#include "GameEngineJEC.h"
#include "MyPlayerControllerActor.h"
#include "PlayerActor.h"


//コンストラクタ
MyPlayerControllerActor::MyPlayerControllerActor(Game* game, Actor* parent)
	:PlayerControllerActor(game, parent)
{
}

//デストラクタ
MyPlayerControllerActor::~MyPlayerControllerActor()
{
}

void MyPlayerControllerActor::SetUpInputComponent()
{
	mpInputCom->BindAxis(
		"MoveForward", [this](float value) {
			if (GetPawn())
				GetPawn()->AddMovementInput(Vector3::Forward * value);
		}
	);

	mpInputCom->BindAxis(
		"MoveRight", [this](float value) {
			if (GetPawn())
				GetPawn()->AddMovementInput(Vector3::Right * value);
		}
	);

	mpInputCom->BindAction(
		"Fire", EPressed, [this](bool state) {
			if (!mpControlledPawn) return;
			static_cast<PlayerActor*>(mpControlledPawn)->Attack();
		}
	);

	mpInputCom->BindAction(
		"Jump", EPressed, [this](bool state) {
			if (!mpControlledPawn) return;
			static_cast<PlayerActor*>(mpControlledPawn)->Jump();
		}
	);
}

void MyPlayerControllerActor::ClearInputComponent()
{
	mpInputCom->RemoveBindAxis("MoveForward");
	mpInputCom->RemoveBindAxis("MoveRight");
	mpInputCom->RemoveBindAction("Fire");
	mpInputCom->RemoveBindAction("Jump");
}
