#pragma once
#include "Actor.h"

/**
 * @brief コントローラーアクター基底
 */
class ControllerActor : public Actor
{
public:
    /**
     * @brief コンストラクタ
     * @param game Gameインスタンス
     * @param parent 親アクター
     */
    ControllerActor(class Game* game, Actor* parent = nullptr);

    /**
     * @brief デストラクタ
     */
    ~ControllerActor();

    /**
     * @brief 操作対象Pawn取得
     */
    class PawnActor* GetPawn() { return mpControlledPawn; }

    virtual void Possess(class PawnActor* pPawn);
    virtual void UnPossess();

protected:
    class PawnActor* mpControlledPawn;
};
