#pragma once
#include "GameEngineJEC.h"

// タイトルシーン内での処理を行うクラス.
class TimeLineTestScene : public Scene {
private:

public:
	/**
	* コンストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	TimeLineTestScene(class Game* game);
	
	/**
	* デストラクタ
	*
	*/
	~TimeLineTestScene();
	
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