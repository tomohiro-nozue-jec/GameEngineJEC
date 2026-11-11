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
 * @file Actor.h
 * @brief アクターの基底クラス
 * @author Sanjay Madhav
 */

#pragma once
#include <unordered_map>
#include <string>
#include <vector>
#include "JecMath.h"
#include <cstdint>
#include "SceneComponent.h"
#include "ColliderComponent.h"
#include "Entity.h"
#include "ExecutionMode.h"

 /**
  * @brief ゲーム内のアクターを表すクラス
  */
class Actor
{
public:
    /** @brief アクターの状態 */
    enum State
    {
        EActive,    /**< 動作中 */
        EPaused,    /**< 一時停止 */
        EDead       /**< 消滅 */
    };

    /**
     * @brief コンストラクタ
     * @param game Gameインスタンスのポインタ
     * @param parent 親アクター（nullptr可）
     */
    Actor(class Game* game, class Actor* parent = nullptr);

    /**
     * @brief デストラクタ
     */
    virtual ~Actor();

    /**
     * @brief アクターの初期化処理
     */
    void Start();

    /**
     * @brief 入力処理
     */
    virtual void ProcessInput();

    /**
     * @brief 全コンポーネントのStartを呼ぶ
     */
    void StartComponents();

    /**
     * @brief アクター固有のStart処理（オーバーライド可）
     */
    virtual void StartActor() {}

    /**
     * @brief アクターの更新処理
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime);

    /**
     * @brief 全コンポーネントのUpdateを呼ぶ
     * @param deltaTime 経過時間
     */
    void UpdateComponents(float deltaTime);

    /**
     * @brief アクター固有のUpdate処理（オーバーライド可）
     * @param deltaTime 経過時間
     */
    virtual void UpdateActor(float deltaTime) {}

    /**
     * @brief アクターの後処理更新
     * @param deltaTime 経過時間
     */
    void UpdateAfter(float deltaTime);

    /**
     * @brief 全コンポーネントのUpdateAfterを呼ぶ
     * @param deltaTime 経過時間
     */
    void UpdateAfterComponents(float deltaTime);

    /**
     * @brief アクター固有のUpdateAfter処理（オーバーライド可）
     * @param deltaTime 経過時間
     */
    virtual void UpdateAfterActor(float deltaTime) {}

    /**
     * @brief ルートコンポーネント取得
     * @return ルートSceneComponent
     */
    [[nodiscard]] SceneComponent* GetRootComponent() { return mRootComponent; }

    /**
     * @brief ルートコンポーネント設定
     * @param component 新しいルート
     */
    void SetRootComponent(SceneComponent* component);

    /**
     * @brief 全コンポーネント取得
     * @return コンポーネント配列
     */
    [[nodiscard]] const std::vector<class Component*>& GetComponents() const { return mComponents; }

    // --- Getter/Setter ---

    /**
     * @brief 位置情報を取得
     * @return アクターの位置
     */
    [[nodiscard]] const Vector3& GetPosition() const { return mRootComponent->GetPosition(); }

    /**
     * @brief 位置情報を設定
     * @param pos 位置
     */
    void SetPosition(const Vector3& pos) { mRootComponent->SetPosition(pos); mRecomputeWorldTransform = true; }

    /**
     * @brief スケールの長さを取得
     * @return スケール長
     */
    [[nodiscard]] float GetScaleLength() const { return mRootComponent->GetScale().Length(); }

    /**
     * @brief スケールを取得
     * @return スケール
     */
    [[nodiscard]] const Vector3& GetScale() const { return mRootComponent->GetScale(); }

    /**
     * @brief スケールを設定
     * @param scale スケール
     */
    virtual void SetScale(Vector3 scale) { mRootComponent->SetScale(scale); mRecomputeWorldTransform = true; }

    /**
     * @brief スケールを一括設定
     * @param scale スケール値
     */
    void SetScale(float scale) { mRootComponent->SetScale(Vector3(scale, scale, scale)); mRecomputeWorldTransform = true; }

    /**
     * @brief 回転（クォータニオン）を取得
     * @return クォータニオン
     */
    [[nodiscard]] const Quaternion& GetRotation() const { return mRootComponent->GetRotation(); }

    /**
     * @brief 回転（クォータニオン）を設定
     * @param rotation クォータニオン
     */
    void SetRotation(const Quaternion& rotation) { mRootComponent->SetRotation(rotation); mRecomputeWorldTransform = true; }

    /**
     * @brief ワールド行列を計算
     */
    void ComputeWorldTransform();

    /**
     * @brief ワールド行列を取得
     * @return ワールド行列
     */
    [[nodiscard]] const Matrix4& GetWorldTransform() const { return mRootComponent->GetWorldTransform(); }

    /**
     * @brief 前方向ベクトル取得
     * @return 前方向ベクトル
     */
    [[nodiscard]] Vector3 GetForward() const { return Vector3::Transform(Vector3::Forward, mRootComponent->GetRotation()); }

    /**
     * @brief 右方向ベクトル取得
     * @return 右方向ベクトル
     */
    [[nodiscard]] Vector3 GetRight() const { return Vector3::Transform(Vector3::Right, mRootComponent->GetRotation()); }

    /**
     * @brief 上方向ベクトル取得
     * @return 上方向ベクトル
     */
    [[nodiscard]] Vector3 GetUp() const { return Vector3::Transform(Vector3::Up, mRootComponent->GetRotation()); }

    /**
     * @brief 指定方向に回転
     * @param forward 向きたい方向
     * @param up 上方向
     */
    void RotateToNewForward(const Vector3& forward, const Vector3& up = Vector3::UnitZ);

    /**
     * @brief 指定したfrom→to方向を向くように回転
     * @param from 始点
     * @param to 終点
     * @param up 上方向
     */
    void RotateToLookAt(const Vector3& from, const Vector3& to, const Vector3& up = Vector3::UnitZ);

    /**
     * @brief 現在位置からtarget方向を向くように回転
     * @param target 注視点
     * @param up 上方向
     */
    void LookAt(const Vector3& target, const Vector3& up = Vector3::UnitZ);

    /**
     * @brief 状態取得
     * @return 状態
     */
    [[nodiscard]] State GetState() const { return mState; }

    /**
     * @brief 状態設定
     * @param state 状態
     */
    void SetState(State state) { mState = state; }

    /**
     * @brief Gameインスタンス取得
     * @return Gameポインタ
     */
    [[nodiscard]] class Game* GetGame() { return mGame; }

    /**
     * @brief 指定型のコンポーネント生成
     * @tparam TComponent コンポーネント型
     * @param updateOrder 更新順序
     * @return 生成したコンポーネント
     */
    template<class TComponent>
    TComponent* CreateComponent(int updateOrder = 100)
    {
        TComponent* component = new TComponent(this, updateOrder);
        if (dynamic_cast<ColliderComponent*>(component) && !(dynamic_cast<ColliderComponent*>(mRootComponent)))
        {
            SetRootComponent(dynamic_cast<SceneComponent*>(component));
        }
        return component;
    }

    /**
     * @brief 指定型のコンポーネント生成（親指定）
     * @tparam TComponent コンポーネント型
     * @param updateOrder 更新順序
     * @param parent 親コンポーネント
     * @return 生成したコンポーネント
     */
    template<class TComponent>
    TComponent* CreateComponent(int updateOrder, class SceneComponent* parent = nullptr)
    {
        TComponent* component = new TComponent(this, updateOrder, parent);
        if (dynamic_cast<ColliderComponent*>(component) && !(dynamic_cast<ColliderComponent*>(mRootComponent)))
        {
            SetRootComponent(dynamic_cast<SceneComponent*>(component));
        }
        return component;
    }

    /**
     * @brief ルートコンポーネント生成
     * @tparam TComponent コンポーネント型
     * @param updateOrder 更新順序
     * @return 生成したコンポーネント
     */
    template<class TComponent>
    TComponent* CreateRootComponent(int updateOrder = 100)
    {
        TComponent* component = new TComponent(this, updateOrder);
        SetRootComponent(component);
        return component;
    }

    /**
     * @brief コンポーネント追加
     * @param component 追加するコンポーネント
     */
    void AddComponent(class Component* component);

    /**
     * @brief コンポーネント削除
     * @param component 削除するコンポーネント
     */
    void RemoveComponent(class Component* component);

    /**
     * @brief 指定型のコンポーネント取得
     * @tparam T 取得したい型
     * @return 指定型のコンポーネント
     */
    template <class T> T* GetComponent(void) const
    {
        for (auto comp : mComponents)
        {
            if (auto component = dynamic_cast<T*>(comp); component != nullptr)
                return component;
        }
        return nullptr;
    }

    /**
     * @brief 指定型のコンポーネントを複数取得
     * @tparam T 取得したい型
     * @return 指定型のコンポーネント配列
     */
    template <class T> std::vector<T*> GetComponents() const
    {
        std::vector<T*> components;
        for (auto comp : mComponents)
        {
            if (auto component = dynamic_cast<T*>(comp); component != nullptr)
                components.push_back(component);
        }
        return components;
    }

    /**
     * @brief レイヤー取得
     * @return レイヤー名
     */
    [[nodiscard]] std::string GetLayer() const { return mLayer; }

    // --- 衝突・トリガーイベント ---

    /**
     * @brief 他のコライダと接触したとき
     * @param other 衝突イベントデータ
     */
    virtual void OnCollisionEnter(const class Collision& other);

    /**
     * @brief 他のコライダと接触中のとき
     */
    virtual void OnCollisionStay();

    /**
     * @brief 他のコライダと離れたとき
     * @param other 衝突イベントデータ
     */
    virtual void OnCollisionExit(const class Collision& other);

    /**
     * @brief 他のトリガーコリジョンと接触したとき
     * @param other 衝突イベントデータ
     */
    virtual void OnTriggerEnter(const class Collision& other);

    /**
     * @brief 他のトリガーコリジョンと接触中のとき
     */
    virtual void OnTriggerStay();

    /**
     * @brief 他のトリガーコリジョンと離れたとき
     * @param other 衝突イベントデータ
     */
    virtual void OnTriggerExit(const class Collision& other);

    /**
     * @brief 他のコライダと接触したとき（2D）
     * @param other 衝突イベントデータ
     */
    virtual void OnCollisionEnter2D(const class Collision2D& other);

    /**
     * @brief 他のコライダと接触中のとき（2D）
     */
    virtual void OnCollisionStay2D();

    /**
     * @brief 他のコライダと離れたとき（2D）
     * @param other 衝突イベントデータ
     */
    virtual void OnCollisionExit2D(const class Collision2D& other);

    /**
     * @brief 他のトリガーコリジョンと接触したとき（2D）
     * @param other 衝突イベントデータ
     */
    virtual void OnTriggerEnter2D(const class Collision2D& other);

    /**
     * @brief 他のトリガーコリジョンと接触中のとき（2D）
     */
    virtual void OnTriggerStay2D();

    /**
     * @brief 他のトリガーコリジョンと離れたとき（2D）
     * @param other 衝突イベントデータ
     */
    virtual void OnTriggerExit2D(const class Collision2D& other);

    /**
     * @brief 名前を設定
     * @param name 名前
     */
    void SetName(const std::string& name) { mName = name; }

    /**
     * @brief 名前を取得
     * @return 名前
     */
    [[nodiscard]] std::string GetName() const { return mName; }

    // --- ExecutionMode / Entity連携 ---

    /**
     * @brief 実行モードを取得
     * @return 現在のExecutionMode
     */
    [[nodiscard]] ExecutionMode GetExecutionMode() const { return mExecutionMode; }

    /**
     * @brief 実行モードを設定する
     * @param mode 設定したいExecutionMode
     * @note HybridまたはEntityOnlyに変更する場合は、
     *       別途 BindEntity() でEntityを明示的に紐付けること
     */
    void SetExecutionMode(ExecutionMode mode) { mExecutionMode = mode; }

    /**
     * @brief Entityを明示的に紐付ける
     * @param entity 紐付け対象のEntity
     * @note Hybrid/EntityOnly運用時に、利用者が明示的に呼び出す想定
     *       （自動生成は行わない）
     */
    void BindEntity(const Entity& entity) { mEntity = entity; }

    /**
     * @brief 紐付けられているEntityを取得
     * @return Entity（未紐付けの場合はEntity::Invalid()相当の値）
     */
    [[nodiscard]] const Entity& GetEntity() const { return mEntity; }

    /**
     * @brief Entityが紐付けられているかどうか
     * @return 紐付けられていればtrue
     */
    [[nodiscard]] bool HasEntity() const { return !mEntity.IsNull(); }

protected:
    /**
     * @brief ワールド行列再計算フラグ
     */
    bool mRecomputeWorldTransform{ true };

private:
    /**
     * @brief アクターの状態
     */
    State mState{ EActive };

    /**
     * @brief レイヤー名
     */
    std::string mLayer{ "Default" };

    /**
     * @brief アタッチされているコンポーネント
     */
    std::vector<class Component*> mComponents{};

    /**
     * @brief Gameインスタンス
     */
    class Game* mGame{ nullptr };

    /**
     * @brief ルートコンポーネント
     */
    SceneComponent* mRootComponent{ nullptr };

    /**
     * @brief アクター名
     */
    std::string mName{ "" };

    /**
     * @brief 実行モード（デフォルトは従来通りActorOnly）
     */
    ExecutionMode mExecutionMode{ ExecutionMode::ActorOnly };

    /**
     * @brief 紐付けられたEntity（未紐付け時はIndex/Generationともに0）
     */
    Entity mEntity{};
};