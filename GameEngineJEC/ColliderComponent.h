// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "SceneComponent.h"
#include "JecMath.h"
#include "BulletDynamics\Dynamics\btActionInterface.h"
#include <map>

/**
 * @brief 3Dコライダーコンポーネント
 */
class ColliderComponent : public SceneComponent, public btActionInterface
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    ColliderComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    ~ColliderComponent();

    /**
     * @brief 初期化処理
     * ColliderComponentから形状・物理パラメータを取得し、btRigidBodyを生成
     */
    void Start() override;

    /**
     * @brief ゴーストオブジェクト取得
     * @return ゴーストオブジェクト
     */
    class btPairCachingGhostObject* GetGhostObject() { return mpGhostObject; }

    /**
     * @brief コリジョンシェイプ取得
     * @return コリジョンシェイプ
     */
    class btCollisionShape* GetCollisionShape() { return mpColShape; }

    /**
     * @brief 更新処理
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime);

    /**
     * @brief トリガー設定
     * @param isTrigger トリガーかどうか
     */
    void SetIsTrigger(bool isTrigger) { mIsTrigger = isTrigger; }

    /**
     * @brief トリガー判定
     * @return トリガーならtrue
     */
    bool IsTrigger() { return mIsTrigger; }

    /**
     * @brief 剛体設定
     * @param isRigidBody 剛体かどうか
     */
    void SetIsRigidBody(bool isRigidBody) { mIsRigidBody = isRigidBody; }

    /**
     * @brief 滞在判定
     * @param pco 対象コリジョンオブジェクト
     * @return 滞在中ならtrue
     */
    bool IsStayEx(class btCollisionObject* pco) { return mIsStayEx[pco]; }

    /**
     * @brief 滞在状態設定
     * @param pco 対象コリジョンオブジェクト
     * @param isStay 滞在中か
     */
    void SetIsStayEx(class btCollisionObject* pco, bool isStay) { mIsStayEx[pco]= isStay; }

    /**
     * @brief 進入判定
     * @param pco 対象コリジョンオブジェクト
     * @return 進入時true
     */
    bool IsEnter(class btCollisionObject* pco) {
        return mCount[pco] == 0;
    }

    /**
     * @brief 滞在判定
     * @param pco 対象コリジョンオブジェクト
     * @return 滞在時true
     */
    bool IsStay(class btCollisionObject* pco) {
        return mCount[pco] > 0;
    }

    /**
     * @brief 離脱判定
     * @param pco 対象コリジョンオブジェクト
     * @return 離脱時true
     */
    bool IsExit(class btCollisionObject* pco) {
        return mCount[pco] > 0;
    }

    /**
     * @brief カウント加算
     * @param pco 対象コリジョンオブジェクト
     */
    void IncCount(class btCollisionObject* pco) { mCount[pco]++; }

    /**
     * @brief カウントクリア
     * @param pco 対象コリジョンオブジェクト
     */
    void ClearCount(class btCollisionObject* pco) { mCount[pco]= 0; }

    /**
     * @brief 摩擦係数設定
     * @param f 摩擦係数
     */
    void SetFriction(float f);

    /**
     * @brief 摩擦係数取得
     * @return 摩擦係数
     */
    float GetFriction();

    /**
     * @brief 反発係数設定
     * @param f 反発係数
     */
    void SetRestitution(float f);

    /**
     * @brief 反発係数取得
     * @return 反発係数
     */
    float GetRestitution();

    /**
     * @brief 中心座標取得
     * @return 中心座標
     */
    Vector3 GetCenter() { return mCenter; }

    // 各種初期化関数
    virtual void InitCollisionObject(const class Vector3& center) {};
    virtual void InitCollisionObject(const class Vector3& center, const class Vector3& size) {};
    virtual void InitCollisionObject(const class Vector3& center, const class Vector2& size) {};
    virtual void InitCollisionObject(const class Vector3& center, float radius) {};
    virtual void InitCollisionObject(const class Vector3& center, float radius, float height) {};
    virtual void InitCollisionObject(const class Vector3& center, float height, float width, float depth) {};
    virtual void InitCollisionObject(const class Vector3& center, const class Vector3& normal, float constant) {};

    /**
     * @brief Bullet物理アクション更新
     * @param collisionWorld コリジョンワールド
     * @param deltaTimeStep 時間ステップ
     */
    void updateAction(class btCollisionWorld* collisionWorld, btScalar deltaTimeStep) override;

    /**
     * @brief 位置再計算
     */
    void ReloadTranslate();

    /**
     * @brief デバッグ描画
     * @param debugDrawer デバッグ描画インターフェース
     */
    void debugDraw(btIDebugDraw* debugDrawer) override {}

protected:
    /**
     * @brief ゴーストオブジェクト
     */
    class btPairCachingGhostObject* mpGhostObject;

    /**
     * @brief コリジョンシェイプ
     */
    class btCollisionShape* mpColShape;

    /**
     * @brief 中心座標
     */
    Vector3 mCenter;

    /**
     * @brief トリガーフラグ
     */
    bool mIsTrigger;

    /**
     * @brief 剛体フラグ
     */
    bool mIsRigidBody;

    /**
     * @brief 滞在状態マップ
     */
    std::map<class btCollisionObject *, bool> mIsStayEx;

    /**
     * @brief カウントマップ
     */
    std::map<class btCollisionObject*, int> mCount;
};
