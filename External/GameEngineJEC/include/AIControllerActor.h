#pragma once
#include "ControllerActor.h"
#include "AIControllerComponent.h"
#include <string>
#include <any>

/**
 * @brief AIコントローラーアクター
 */
class AIControllerActor : public ControllerActor
{
public:
    /**
     * @brief コンストラクタ
     * @param game Gameインスタンス
     * @param parent 親アクター
     */
    AIControllerActor(class Game* game, Actor* parent = nullptr);

    /**
     * @brief デストラクタ
     */
    ~AIControllerActor();

    /**
     * @brief ステートマシンのステート変更
     * @param name ステート名
     */
    int ChangeState(const std::string& name) {
        return mpAICtrlComp->ChangeState(name);
    }

    /**
     * @brief AI用パラメータ設定
     * @param name パラメータ名
     * @param param 値
     */
    template<class InBB>
    void SetParam(const std::string& name, InBB param) {
        mpAICtrlComp->SetParam(name, param);
    }

    /**
     * @brief AI用ステートマシンの生成&登録
     */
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
