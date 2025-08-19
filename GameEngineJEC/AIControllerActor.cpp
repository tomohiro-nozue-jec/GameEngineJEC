#include "AIControllerActor.h"
#include "PawnActor.h"

/**
 * @brief AIコントローラーアクターのコンストラクタ
 */
AIControllerActor::AIControllerActor(Game* game, Actor* parent)
    : ControllerActor(game, parent)
{
    mpAICtrlComp = CreateComponent<AIControllerComponent>();
}

/**
 * @brief デストラクタ
 */
AIControllerActor::~AIControllerActor()
{
}

/**
 * @brief Pawnの所持
 */
void AIControllerActor::Possess(PawnActor* pPawn)
{
    ControllerActor::Possess(pPawn);
    pPawn->Possess();
}

/**
 * @brief Pawnの所持解除
 */
void AIControllerActor::UnPossess()
{
    ControllerActor::UnPossess();
}