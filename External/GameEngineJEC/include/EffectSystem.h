// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2021 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <Effekseer.h>
#include <EffekseerRendererGL.h>

/**
 * @brief Effekseerベースのエフェクト管理システム
 */
class EffectSystem
{
public:
    /**
     * @brief コンストラクタ
     * @param game 親Gameインスタンス
     */
    EffectSystem(class Game* game);
    /**
     * @brief デストラクタ
     */
    ~EffectSystem();

    /**
     * @brief 初期化
     */
    bool Initialize();
    /**
     * @brief 終了処理
     */
    void Shutdown();
    /**
     * @brief 全エフェクトデータのアンロード
     */
    void UnloadData();
    /**
     * @brief 指定ファイルのエフェクトデータをアンロード
     * @param fileName ファイル名
     */
    void UnloadData(const std::string& fileName);

    /**
     * @brief Effekseerマネージャ取得
     */
    Effekseer::ManagerRef GetManager() { return mManager; }
    /**
     * @brief Effekseerレンダラ取得
     */
    EffekseerRendererGL::RendererRef GetRenderer() { return mRenderer; }
    /**
     * @brief エフェクトハンドル取得
     * @param fileName ファイル名
     */
    Effekseer::Handle GetEffect(const std::string& fileName);

    /**
     * @brief エフェクトコンポーネント追加
     * @param effect 追加するコンポーネント
     */
    void AddEffectComp(class EffectComponent* effect);
    /**
     * @brief エフェクトコンポーネント削除
     * @param effect 削除するコンポーネント
     */
    void RemoveEffectComp(class EffectComponent* effect);

    /**
     * @brief 全エフェクト描画
     */
    void Draw();

    /**
     * @brief 射影行列の設定
     * @param matrix 射影行列
     */
    void SetProjectionMatrix(const class Matrix4& matrix);
    /**
     * @brief カメラ行列の設定
     * @param matrix カメラ行列
     */
    void SetCameraMatrix(const class Matrix4& matrix);

    /**
     * @brief エフェクトのワールド行列設定
     * @param handler ハンドル
     * @param mat 行列
     */
    void SetEffectMatrix(Effekseer::Handle handler, const Effekseer::Matrix43& mat);

private:
    /** @brief 親Gameインスタンス */
    class Game* mGame;
    /** @brief Effekseerマネージャ */
    Effekseer::ManagerRef mManager;
    /** @brief Effekseerレンダラ */
    EffekseerRendererGL::RendererRef mRenderer;
    /** @brief ロード済みエフェクト */
    std::unordered_map<std::string, Effekseer::EffectRef> mEffects;
    /** @brief 全エフェクトコンポーネント */
    std::vector<class EffectComponent*> mEffectComps;
};
