#pragma once
#include "GameEngineJEC.h"

// タイトルシーン内での処理を行うクラス.
class ECSTestScene : public Scene {
private:
	static constexpr size_t kCubeCount = 10000;
	std::vector<Entity> mCubeEntities{};
	std::vector<CubeActor*> mCubeActors{};
	std::vector<float> mEcsBaseForwardSpeeds{};
	MovementSystem mMovementSystem{};

	static constexpr size_t kComponentCubeCount = 10000;
	std::vector<CubeActor*> mComponentCubeActors{};
	std::vector<MoveComponent*> mComponentMoveComponents{};
	std::vector<float> mComponentBaseForwardSpeeds{};

	bool mUseEcsMode{ true };

public:
	/**
	* コンストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	ECSTestScene(class Game* game);
	
	/**
	* デストラクタ
	*
	*/
	~ECSTestScene();
	
	/**
	* データのロード（シーン切り替え時の始めに実行）
	*
	*/
	void LoadData() override;

	/**
	* データのアンロード（シーン切り替え時の終わりに実行）
	*
	*/
	void UnloadData() override;

	/**
	* 更新処理
	*
	*/
	void UpdateGame() override;

	/**
	* 更新処理（UpdateGame()がすべて終わった後に行われる）
	*
	*/
	void UpdateAfterGame() override;

	/**
	* 画面出力
	*
	*/
	void GenerateOutput() override;
};