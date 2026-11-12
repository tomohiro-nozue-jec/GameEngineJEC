// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// 
// Add SceneManager By Tomohiro Nozue
// ----------------------------------------------------------------

#pragma once

#include <unordered_map>
#include <string>
#include <vector>
#include <memory>
#include "JecMath.h"
#include "SoundEvent.h"
#include <SDL/SDL_types.h>
#include "Scene.h"
#include "Renderer.h"
#include "EntityRegistry.h"
#include "ComponentDataPool.h"
#include "TransformData.h"
#include "VelocityData.h"
#include "LifetimeData.h"

/**
 * @brief ゲーム全体を管理するクラス
 */
class Game
{
public:
    /**
     * @brief Gameクラスのコンストラクタ
     */
    Game();

    /**
     * @brief ゲームの初期化
     * @return 初期化成功時はtrue
     */
    virtual bool Initialize();

    /**
     * @brief メインループの実行
     */
    void RunLoop();

    /**
     * @brief ゲームの終了処理
     */
    void Shutdown();

    /**
     * @brief レンダラー取得
     * @return Rendererポインタ
     */
    class Renderer* GetRenderer() const { return mRenderer; }

    /**
     * @brief オーディオシステム取得
     * @return AudioSystemポインタ
     */
    class AudioSystem* GetAudioSystem() const { return mAudioSystem; }

    /**
     * @brief エフェクトシステム取得
     * @return EffectSystemポインタ
     */
    class EffectSystem* GetEffectSystem() const { return mEffectSystem; }

    /**
     * @brief 物理ワールド（拡張）取得
     * @return PhysWorldExポインタ
     */
    class PhysWorldEx* GetPhysWorldEx() const { return mPhysWorldEx; }

    /**
     * @brief 2D物理ワールド取得
     * @return PhysBox2Dポインタ
     */
    class PhysBox2D* GetPhysBox2D() const { return mPhysBox2D; }

    /**
     * @brief 入力システム取得
     * @return InputSystemポインタ
     */
    class InputSystem* GetInputSystem() const { return mInputSystem; }

    /**
     * @brief アクター生成（テンプレート）
     * @tparam TActor 生成するアクター型
     * @param parent 親アクター（nullptr可）
     * @return 生成されたアクター
     */
    template<class TActor>
    TActor* SpawnActor(class Actor* parent = nullptr)
    {
        return new TActor(this, parent);
    }

    /**
     * @brief Entityを生成する（Actorとは独立）
     * @return 生成されたEntity
     */
    [[nodiscard]] Entity SpawnEntity();

    /**
     * @brief Entityを破棄する（関連ComponentDataも除去）
     * @param entity 破棄対象Entity
     * @return 破棄に成功したらtrue
     */
    bool DestroyEntity(const Entity& entity);

    /**
     * @brief Entityが有効かどうかを判定する
     * @param entity 判定対象Entity
     * @return 有効ならtrue
     */
    [[nodiscard]] bool IsEntityAlive(const Entity& entity) const { return mEntityRegistry.IsValid(entity); }

    /**
     * @brief TransformDataプールを取得
     */
    [[nodiscard]] ComponentDataPool<TransformData>& GetTransformDataPool() { return mTransformDataPool; }

    /**
     * @brief VelocityDataプールを取得
     */
    [[nodiscard]] ComponentDataPool<VelocityData>& GetVelocityDataPool() { return mVelocityDataPool; }

    /**
     * @brief LifetimeDataプールを取得
     */
    [[nodiscard]] ComponentDataPool<LifetimeData>& GetLifetimeDataPool() { return mLifetimeDataPool; }

    /**
     * @brief TransformDataプールを取得（const）
     */
    [[nodiscard]] const ComponentDataPool<TransformData>& GetTransformDataPool() const { return mTransformDataPool; }

    /**
     * @brief VelocityDataプールを取得（const）
     */
    [[nodiscard]] const ComponentDataPool<VelocityData>& GetVelocityDataPool() const { return mVelocityDataPool; }

    /**
     * @brief LifetimeDataプールを取得（const）
     */
    [[nodiscard]] const ComponentDataPool<LifetimeData>& GetLifetimeDataPool() const { return mLifetimeDataPool; }

    /**
     * @brief レイヤー情報取得
     * @return レイヤー名とアクター配列のマップ
     */
    const std::unordered_map<std::string, std::vector<Actor*>>& GetLayer() const { return mLayer; }

    /**
     * @brief 全アクター取得
     * @return アクター配列
     */
    const std::vector<class Actor*>& GetActors() const { return mActors; }

    /**
     * @brief 保留中アクター取得
     * @return 保留中アクター配列
     */
    const std::vector<class Actor*>& GetPendingActors() const { return mPendingActors; }

    /**
     * @brief Start待ちアクター取得
     * @return Start待ちアクター配列
     */
    const std::vector<class Actor*>& GetStartActors() const { return mStartActors; }

    /**
     * @brief 名前からアクター検索
     * @param name アクター名
     * @return 見つかったアクター（なければnullptr）
     */
    class Actor* FindActor(const std::string name) const;

    /**
     * @brief アクター更新中かどうか
     * @return 更新中ならtrue
     */
    bool GetUpdatingActors() const { return mUpdatingActors; }

    /**
     * @brief 保留中アクターをクリア
     */
    void ClearPendingActors() { mPendingActors.clear(); }

    /**
     * @brief Start待ちアクターをクリア
     */
    void ClearStartActors() { mStartActors.clear(); }

    /**
     * @brief UIスタック取得
     * @return UIScreen配列
     */
    std::vector<class UIScreen*>& GetUIStack() { return mUIStack; }

    /**
     * @brief UI画面をスタックに追加
     * @param screen 追加するUIScreen
     */
    void PushUI(class UIScreen* screen);

    /**
     * @brief PrintString生成
     * @return PrintStringポインタ
     */
    class PrintString* CreatePrintString(void);

    /**
     * @brief PrintString配列取得
     * @return PrintString配列
     */
    std::vector<class PrintString*>& GetPrintStrings() { return mPrintStrings; }

    /**
     * @brief PrintString追加
     * @param printString 追加するPrintString
     */
    void AddPrintString(class PrintString* printString);

    /**
     * @brief PrintString削除
     * @param printString 削除するPrintString
     */
    void RemovePrintString(class PrintString* printString);

    /**
     * @brief HUD取得
     * @return HUDポインタ
     */
    class HUD* GetHUD() { return mHUD; }

    /**
     * @brief HUD設定
     * @param hud 設定するHUD
     */
    void SetHUD(class HUD* hud) { mHUD = hud; }

    /**
     * @brief ゲーム状態
     */
    enum GameState
    {
        EGameplay,  ///< ゲームプレイ中
        EPaused,    ///< ポーズ中
        EQuit       ///< 終了
    };

    /**
     * @brief 現在のゲーム状態取得
     * @return ゲーム状態
     */
    GameState GetState() const { return mGameState; }

    /**
     * @brief ゲーム状態設定
     * @param state 新しい状態
     */
    void SetState(GameState state) { mGameState = state; }

    /**
     * @brief アクター更新フラグ設定
     * @param flag trueで更新
     */
    void SetUpdatingActors(bool flag) { mUpdatingActors = flag; }

    /**
     * @brief シーン切り替え
     * @param scene 新しいシーン
     */
    void SetScene(std::unique_ptr<Scene> scene) {
        if (mNowScene) {
            mNowScene->UnloadData();
            mNowScene.reset();
        }
        mNowScene = std::move(scene);
        mNowScene->LoadData();
    }

    /**
     * @brief シーンのタイムディレーション設定
     * @param timeDilation タイムスケール
     */
    void SetTimeDilation(float timeDilation) {
        if (mNowScene) {
            mNowScene->SetTimeDilation(timeDilation);
        }
    }

    /**
     * @brief シーンのデルタタイム取得
     * @return デルタタイム
     */
    float GetDeltaTime() {
        if (mNowScene) {
            return mNowScene->GetDeltaTime();
        }
        return 0.f;
    }

    /**
     * @brief フォント取得
     * @param fileName フォントファイル名
     * @return Fontポインタ
     */
    class Font* GetFont(const std::string& fileName);

    /**
     * @brief テキストファイル読み込み
     * @param fileName ファイル名
     */
    void LoadText(const std::string& fileName);

    /**
     * @brief キーからテキスト取得
     * @param key テキストキー
     * @return 対応するテキスト
     */
    const std::string& GetText(const std::string& key);

    /**
     * @brief スケルトン取得
     * @param fileName ファイル名
     * @return Skeletonポインタ
     */
    class Skeleton* GetSkeleton(const std::string& fileName);

    /**
     * @brief アニメーション取得
     * @param fileName ファイル名
     * @return Animationポインタ
     */
    class Animation* GetAnimation(const std::string& fileName);

    /**
     * @brief スケルトンデータ解放
     * @param fileName ファイル名
     */
    void UnloadSkeletonData(const std::string& fileName);

    /**
     * @brief アニメーションデータ解放
     * @param fileName ファイル名
     */
    void UnloadAnimationData(const std::string& fileName);

private:
    friend class Actor;
    friend class Scene;

    /**
     * @brief アクター追加（内部管理用）
     * @param actor 追加するアクター
     */
    void AddActor(class Actor* actor);

    /**
     * @brief アクター削除（内部管理用）
     * @param actor 削除するアクター
     */
    void RemoveActor(class Actor* actor);

    /**
     * @brief 入力処理
     */
    void ProcessInput();

    /**
     * @brief キー入力処理
     * @param key 入力キー
     */
    void HandleKeyPress(int key);

    // --- メンバ変数 ---

    std::vector<class Actor*> mActors; ///< 全アクター
    std::unordered_map<std::string, class Font*> mFonts; ///< フォントマップ
    std::unordered_map<std::string, class Skeleton*> mSkeletons; ///< スケルトンマップ
    std::unordered_map<std::string, class Animation*> mAnims; ///< アニメーションマップ

    std::vector<class UIScreen*> mUIStack; ///< UIスタック
    std::vector<class PrintString*> mPrintStrings; ///< PrintString配列

    std::unordered_map<std::string, std::string> mText; ///< テキストローカライズ用マップ
    std::vector<class Actor*> mPendingActors; ///< 保留中アクター
    std::vector<class Actor*> mStartActors; ///< Start待ちアクター

    class Renderer* mRenderer; ///< レンダラー
    class AudioSystem* mAudioSystem; ///< オーディオシステム
    class EffectSystem* mEffectSystem; ///< エフェクトシステム
    class PhysWorldEx* mPhysWorldEx; ///< 物理ワールド（拡張）
    class PhysBox2D* mPhysBox2D; ///< 2D物理ワールド
    class HUD* mHUD; ///< HUD
    class InputSystem* mInputSystem; ///< 入力システム

    GameState mGameState; ///< ゲーム状態
    bool mUpdatingActors; ///< アクター更新中フラグ

    std::unordered_map<std::string, std::vector<Actor*>> mLayer; ///< レイヤーマップ

    std::unique_ptr<Scene> mNowScene; ///< 現在のシーン

    EntityRegistry mEntityRegistry; ///< Entityレジストリ
    ComponentDataPool<TransformData> mTransformDataPool; ///< TransformDataプール
    ComponentDataPool<VelocityData> mVelocityDataPool; ///< VelocityDataプール
    ComponentDataPool<LifetimeData> mLifetimeDataPool; ///< LifetimeDataプール
};
