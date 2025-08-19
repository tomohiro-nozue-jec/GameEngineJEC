// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2021 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

#include <vector>
#include <SDL/SDL_types.h>

/**
 * @file Scene.h
 * @brief シーン基底クラスの宣言
 */

/**
 * @brief ゲームシーンを管理する基底クラス
 */
class Scene {
private:
    float mDeltaTime;        ///< 前フレームからの経過時間
    float mTimeDilation;     ///< タイムスケール
    Uint32 mTicksCount;      ///< システム時間

protected:
    class Game* mGame;           ///< ゲームインスタンス
    class PrintString* mDebugPrint; ///< デバッグ用文字列表示

public:
    /**
     * @brief Sceneのコンストラクタ
     * @param game ゲームインスタンス
     */
    Scene(class Game* game);

    /**
     * @brief Sceneのデストラクタ
     */
    virtual ~Scene();

    /**
     * @brief ゲームロジックの更新（継承先で実装）
     */
    virtual void UpdateGame();

    /**
     * @brief ゲームロジック更新後の処理（継承先で実装）
     */
    virtual void UpdateAfterGame();

    /**
     * @brief 出力生成（継承先で実装）
     */
    virtual void GenerateOutput();

    /**
     * @brief シーンデータのロード（継承先で実装）
     */
    virtual void LoadData();

    /**
     * @brief シーンデータのアンロード（継承先で実装）
     */
    virtual void UnloadData();

    /**
     * @brief 前フレームからの経過時間を取得
     * @return デルタタイム
     */
    float GetDeltaTime() { return mDeltaTime; }

    /**
     * @brief タイムスケールを設定
     * @param timeDilation タイムスケール
     */
    void SetTimeDilation(float timeDilation) { mTimeDilation = timeDilation; }
};
