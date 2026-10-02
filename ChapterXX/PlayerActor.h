#pragma once
#include "GameEngineJEC.h"

class PlayerActor : public Actor
{
public:
	PlayerActor(class Game* game,class Actor * parent= nullptr);

	void SetVisible(bool visible);

private:
    /**
     * @brief スケルタルメッシュコンポーネント
     */
    class SkeletalMeshComponent* mMeshComp;

    /**
     * @brief キャラクター移動コンポーネント
     */
    class CharacterMoveComponent* mCharMoveComp;

    /**
     * @brief アニメーションコントローラーコンポーネント
	 */
	class AnimationControllerComponent *mAnimCtrlComp;

};
