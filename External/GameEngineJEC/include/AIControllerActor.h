#pragma once
#include "ControllerActor.h"
#include "AIControllerComponent.h"
#include <string>
#include <any>

class AIControllerActor : public ControllerActor
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	AIControllerActor(class Game* game, Actor* parent = nullptr);

	/**
	* デストラクタ
	*
	*/
	~AIControllerActor();

	//ステートマシンのステート変更
	int ChangeState(const std::string& name) {
		return mpAICtrlComp->ChangeState(name);
	}

	//AI用パラメータ設定
	template<class InBB>
	void SetParam(const std::string& name, InBB param) {
		mpAICtrlComp->SetParam(name, param);
	}

	//AI用ステートマシンの生成&登録
	template<class TStateMachine>
	void CreateStateMachine()
	{
		mpAICtrlComp->CreateStateMachine<TStateMachine>();
	}
	
	void Possess(PawnActor* pPawn) override;
	void UnPossess() override;

private:
	AIControllerComponent* mpAICtrlComp;
};
