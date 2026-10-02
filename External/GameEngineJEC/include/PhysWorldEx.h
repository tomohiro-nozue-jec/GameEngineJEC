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
 * @brief 3D物理ワールドを管理するクラス
 */
class PhysWorldEx
{
public:
    /**
     * @brief PhysWorldExのコンストラクタ
     * @param game ゲームインスタンス
     */
    explicit PhysWorldEx(class Game* game);

    /**
     * @brief 衝突情報を格納する構造体
     */
    struct CollisionInfo
    {
        /**
         * @brief 衝突点
         */
        Vector3 mPoint{};
        /**
         * @brief 衝突法線
         */
        Vector3 mNormal{};
        /**
         * @brief 衝突した剛体コンポーネント
         */
        class RigidBodyComponent* mRigitBody{nullptr};
        /**
         * @brief 衝突したアクター
         */
        class Actor* mActor{nullptr};
    };

    /**
     * @brief レイキャストの結果を格納する構造体
     */
    struct RayHitResults
    {
        /**
         * @brief 衝突した数
         */
        std::vector<class Actor*> mpActors{};
        /**
         * @brief 衝突したコンポーネント
         */
        std::vector<class Component*> mpComponents{};
        /**
         * @brief 距離の2乗
         */
        std::vector<float> lengthSqs{};
        /**
         * @brief ヒットした割合（fromからtoまでの0.0～1.0）
         */
        std::vector<float> mHitFractions{};
        /**
         * @brief ヒットした位置
         */
        std::vector<Vector3> mHitPoints{};
        /**
         * @brief ヒットした法線
         */
        std::vector<Vector3> mHitNormals{};
    };

    /**
     * @brief 物理ワールドの初期化
     * @return 成功時true
     */
    bool Initialize();

    /**
     * @brief 物理ワールドの終了処理
     */
    void Shutdown();

    /**
     * @brief 物理ワールドの更新
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime);

    /**
     * @brief 剛体コンポーネントを追加
     * @param pRigitBodyComponent 追加するコンポーネント
     */
    void AddRigitBodyComponent(class RigidBodyComponent* pRigitBodyComponent);

    /**
     * @brief 剛体コンポーネントを削除
     * @param pRigitBodyComponent 削除するコンポーネント
     */
    void RemoveRigitBodyComponent(class RigidBodyComponent* pRigitBodyComponent);

    /**
     * @brief 剛体を追加
     * @param pRigitBody 追加する剛体
     */
    void AddRigitBody(class btRigidBody* pRigitBody);

    /**
     * @brief 剛体を削除
     * @param pRigitBody 削除する剛体
     */
    void RemoveRigitBody(class btRigidBody* pRigitBody);

    /**
     * @brief コライダーコンポーネントを追加
     * @param pColliderComponent 追加するコンポーネント
     */
    void AddColliderComponent(class ColliderComponent* pColliderComponent);

    /**
     * @brief コライダーコンポーネントを削除
     * @param pColliderComponent 削除するコンポーネント
     */
    void RemoveColliderComponent(class ColliderComponent* pColliderComponent);

    /**
     * @brief 衝突オブジェクトを追加
     * @param pCollisionObject 追加するオブジェクト
     */
    void AddCollisionObject(class btCollisionObject* pCollisionObject);

    /**
     * @brief 衝突オブジェクトを追加（フィルタ指定）
     * @param pCollisionObject 追加するオブジェクト
     * @param collisionFilterGroup フィルタグループ
     * @param collisionFilterMask フィルタマスク
     */
    void AddCollisionObject(class btCollisionObject* pCollisionObject, int collisionFilterGroup, int collisionFilterMask);

    /**
     * @brief 衝突オブジェクトを削除
     * @param pCollisionObject 削除するオブジェクト
     */
    void RemoveCollisionObject(class btCollisionObject* pCollisionObject);

    /**
     * @brief アクションを追加
     * @param controller 追加するアクション
     */
    void AddAction(class btActionInterface* controller);

    /**
     * @brief アクションを削除
     * @param controller 削除するアクション
     */
    void RemoveAction(class btActionInterface* controller);

    /**
     * @brief レイキャストテスト（結果をコールバックで受け取る）
     * @param from 始点
     * @param to 終点
     * @param rayHitResults 衝突情報を格納する構造体
     */
    void RayTest(const Vector3& from, const Vector3& to, RayHitResults& rayHitResults);

    /**
     * @brief レイキャストテスト
     * @param from 始点
     * @param to 終点
     */
    void RayTestOne(const Vector3& from, const Vector3& to, class Actor** actor=nullptr, class Component** component= nullptr);

private:
    /**
     * @brief ゲームインスタンス
     */
    class Game* mGame{nullptr};
    /**
     * @brief 剛体コンポーネント配列
     */
    std::vector<class RigidBodyComponent*> mpRigitBodyComponents{};
    /**
     * @brief コライダーコンポーネント配列
     */
    std::vector<class ColliderComponent*> mpColliderComponents{};
    /**
     * @brief ブロードフェーズ
     */
    class btBroadphaseInterface* mpBroadphase{nullptr};
    /**
     * @brief 衝突設定
     */
    class btDefaultCollisionConfiguration* mpCollisionConfiguration{nullptr};
    /**
     * @brief 衝突ディスパッチャ
     */
    class btCollisionDispatcher* mpDispatcher{nullptr};
    /**
     * @brief ソルバー
     */
    class btSequentialImpulseConstraintSolver* mpSolver{nullptr};
    /**
     * @brief 物理ワールド
     */
    class btDiscreteDynamicsWorld* mpWorld{nullptr};
};

/**
 * @brief 衝突情報を格納するクラス
 */
class Collision {
public:
    /**
     * @brief コリジョンシェイプ
     */
    class btCollisionShape* mCollider{nullptr};
    /**
     * @brief 衝突点
     */
    Vector3 mPoint{};
    /**
     * @brief 衝突法線
     */
    Vector3 mNormal{};
    /**
     * @brief 衝突インパルス
     */
    float mImpulse{0.0f};
    /**
     * @brief 衝突したアクター
     */
    class Actor* mActor{nullptr};
    /**
     * @brief 剛体コンポーネント
     */
    class RigidBodyComponent* mRBComponet{nullptr};
    /**
     * @brief 変換行列
     */
    Matrix4 mTransform{};
};
