// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <algorithm>
#include <vector>
#include <functional>
#include "JecMath.h"

/**
 * @brief 2D物理ワールド管理クラス
 */
class PhysBox2D
{
public:
    /**
     * @brief コンストラクタ
     * @param game ゲームインスタンス
     */
    explicit PhysBox2D(class Game* game);

    /**
     * @brief 初期化
     * @return 成功時true
     */
    bool Initialize();

    /**
     * @brief 終了処理
     */
    void Shutdown();

    /**
     * @brief 更新
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime);

    /**
     * @brief 剛体コンポーネントの追加
     * @param pRigidBody2DComponent 追加するコンポーネント
     */
    void AddRigidBody2DComponent(class RigidBody2DComponent* pRigidBody2DComponent) {};

    /**
     * @brief 剛体コンポーネントの削除
     * @param pRigidBody2DComponent 削除するコンポーネント
     */
    void RemoveRigidBody2DComponent(class RigidBody2DComponent* pRigidBody2DComponent) {};

    /**
     * @brief 剛体の追加
     * @param pRigidBody2DDef 剛体定義
     * @return 追加されたb2Body
     */
    class b2Body* AddRigidBody2D(class b2BodyDef* pRigidBody2DDef);

    /**
     * @brief 剛体の削除
     * @param pRigidBody2D 削除するb2Body
     */
    void RemoveRigidBody2D(class b2Body* pRigidBody2D);

    /**
     * @brief コライダーコンポーネントの追加
     * @param pCollider2DComponent 追加するコンポーネント
     */
    void AddCollider2DComponent(class Collider2DComponent* pCollider2DComponent);

    /**
     * @brief コライダーコンポーネントの削除
     * @param pCollider2DComponent 削除するコンポーネント
     */
    void RemoveCollider2DComponent(class Collider2DComponent* pCollider2DComponent);

private:
    /// ゲームインスタンス
    class Game* mGame{nullptr};
    /// 剛体コンポーネント配列
    std::vector<class RigidBody2DComponent*> mpRigidBody2DComponents{};
    /// コライダーコンポーネント配列
    std::vector<class Collider2DComponent*> mpCollider2DComponents{};
    /// Box2Dワールド
    class b2World* mpWorld{nullptr};
    /// 衝突リスナー
    class MyContactListener* mpContactListener{nullptr};
};

/**
 * @brief 2D衝突情報
 */
class Collision2D {
public:
    /// 衝突フィクスチャ
    class b2Fixture* mFixture{nullptr};
    /// 衝突点
    Vector3 mPoint{};
    /// 衝突法線
    Vector3 mNormal{};
    /// アクター
    class Actor* mActor{nullptr};
    /// 剛体コンポーネント
    class RigidBody2DComponent* mRBComponet{nullptr};
    /// 変換行列
    Matrix4 mTransform{};
};

#pragma warning(disable : 4099)
#include "box2d.h"
#pragma warning(default : 4099)

/**
 * @brief Box2Dの接触リスナー
 */
class MyContactListener : public b2ContactListener
{
public:
    /**
     * @brief 衝突開始時
     * @param contact 衝突情報
     */
    void BeginContact(b2Contact* contact) override;

    /**
     * @brief 衝突継続時
     * @param contact 衝突情報
     * @return 継続中ならtrue
     */
    bool StayContact(b2Contact* contact);

    /**
     * @brief 衝突終了時
     * @param contact 衝突情報
     */
    void EndContact(b2Contact* contact) override;
};