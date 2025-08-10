// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
//
// Add OnCollision* By Tomohiro Nozue
// Add OnTrigger* By Tomohiro Nozue
// ----------------------------------------------------------------

/**
 * @file Component.h
 * @brief ゲームオブジェクトのコンポーネント基底クラス
 * @author Sanjay Madhav
 */

#pragma once
#include <cstdint>
#include <string>

/**
 * @brief ゲームオブジェクトのコンポーネント基底クラス
 */
class Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 保持者であるアクター
     * @param updateOrder 更新処理の優先順位（小さいほど先に更新）
     */
    Component(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    virtual ~Component();

    /**
     * @brief 初期化処理
     */
    virtual void Start() {}

    /**
     * @brief 更新処理
     * @param deltaTime 1フレームあたりの経過時間（秒）
     */
    virtual void Update(float deltaTime) {}

    /**
     * @brief 更新処理（後）
     * @param deltaTime 1フレームあたりの経過時間（秒）
     */
    virtual void UpdateAfter(float deltaTime) {}

    /**
     * @brief 入力処理
     */
    virtual void ProcessInput() {}

    /**
     * @brief ワールド行列更新時に呼ばれる
     */
    virtual void OnUpdateWorldTransform() {}

    // --- 衝突・トリガーイベント ---

    /**
     * @brief 他のコライダと接触したとき
     * @param other 衝突イベントデータ
     */
    virtual void OnCollisionEnter(const class Collision& other) {}
    /**
     * @brief 他のコライダと接触中のとき
     */
    virtual void OnCollisionStay() {}
    /**
     * @brief 他のコライダと離れたとき
     * @param other 衝突イベントデータ
     */
    virtual void OnCollisionExit(const class Collision& other) {}

    /**
     * @brief 他のトリガーコリジョンと接触したとき
     * @param other 衝突イベントデータ
     */
    virtual void OnTriggerEnter(const class Collision& other) {}
    /**
     * @brief 他のトリガーコリジョンと接触中のとき
     */
    virtual void OnTriggerStay() {}
    /**
     * @brief 他のトリガーコリジョンと離れたとき
     * @param other 衝突イベントデータ
     */
    virtual void OnTriggerExit(const class Collision& other) {}

    /**
     * @brief 他のコライダと接触したとき（2D）
     * @param other 衝突イベントデータ
     */
    virtual void OnCollisionEnter2D(const class Collision2D& other) {}
    /**
     * @brief 他のコライダと接触中のとき（2D）
     */
    virtual void OnCollisionStay2D() {}
    /**
     * @brief 他のコライダと離れたとき（2D）
     * @param other 衝突イベントデータ
     */
    virtual void OnCollisionExit2D(const class Collision2D& other) {}

    /**
     * @brief 他のトリガーコリジョンと接触したとき（2D）
     * @param other 衝突イベントデータ
     */
    virtual void OnTriggerEnter2D(const class Collision2D& other) {}
    /**
     * @brief 他のトリガーコリジョンと接触中のとき（2D）
     */
    virtual void OnTriggerStay2D() {}
    /**
     * @brief 他のトリガーコリジョンと離れたとき（2D）
     * @param other 衝突イベントデータ
     */
    virtual void OnTriggerExit2D(const class Collision2D& other) {}

    /**
     * @brief 保持者であるアクターのポインタを取得
     * @return Actor* 保持者であるアクター
     */
    [[nodiscard]] class Actor* GetOwner() const { return mOwner; }

    /**
     * @brief 更新処理の優先順位を取得
     * @return int 更新順
     */
    [[nodiscard]] int GetUpdateOrder() const { return mUpdateOrder; }

    /**
     * @brief 名前を設定
     * @param name 名前
     */
    void SetName(const std::string& name) { mName = name; }

    /**
     * @brief 名前を取得
     * @return 名前
     */
    [[nodiscard]] const std::string& GetName() const { return mName; }

    /**
     * @brief アクティブ状態を設定
     * @param active trueでアクティブ、falseで非アクティブ
     */
    void SetActive(bool active) { mIsActive = active; }

    /**
     * @brief アクティブ状態を取得
     * @return アクティブならtrue、非アクティブならfalse
     */
    [[nodiscard]] bool GetActive() const { return mIsActive; }

protected:
    /**
     * @brief 保持者であるアクターのポインタ
     */
    class Actor* mOwner{ nullptr };

    /**
     * @brief 更新処理の優先順位
     */
    int mUpdateOrder{ 100 };

private:
    /**
     * @brief コンポーネント名
     */
    std::string mName{ "" };

    /**
     * @brief アクティブ状態
     */
    bool mIsActive{ true };
};
