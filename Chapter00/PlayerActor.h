#pragma once
#include "GameEngineJEC.h"
#include "PlayerAttributeSet.h"

class PlayerActor : public Actor
{
public:
	PlayerActor(class Game* game, class Actor* parent = nullptr);


	void SetVisible(bool visible);

	void OnCollisionEnter(const class Collision& other) override;
	void OnCollisionStay() override;
	void OnCollisionExit(const class Collision& other) override;
private:
    class AnimationControllerComponent* mAnimCtrlComp;
    PlayerAttributeSet mAttributeSet{ 150.0f, 150.0f, 200.0f, 200.0f };

    /**
     * @brief スケルタルメッシュコンポーネント
     */
    class SkeletalMeshComponent* mMeshComp;

    /**
     * @brief キャラクター移動コンポーネント
     */
    class CharacterMoveComponent* mCharMoveComp;
};
