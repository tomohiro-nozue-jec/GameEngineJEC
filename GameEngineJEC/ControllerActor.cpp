#include "ControllerActor.h"
#include "Game.h"
#include "PawnActor.h"

/**
 * @brief コントローラーアクターのコンストラクタ
 */
ControllerActor::ControllerActor(Game* game, Actor* parent)
    : Actor(game, parent)
    , mpControlledPawn(nullptr)
{
}

/**
 * @brief デストラクタ
 */
ControllerActor::~ControllerActor()
{
    if (mpControlledPawn)
        mpControlledPawn->SetController(nullptr);
}

/**
 * @brief Pawnの所持
 */
void ControllerActor::Possess(PawnActor* pPawn)
{
    mpControlledPawn = pPawn;
    pPawn->SetController(this);
}

/**
 * @brief Pawnの所持解除
 */
void ControllerActor::UnPossess()
{
    if (mpControlledPawn) {
        mpControlledPawn->UnPossess();
        mpControlledPawn = nullptr;
    }
}


