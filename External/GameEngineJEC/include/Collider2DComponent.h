// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"
#include "JecMath.h"
#include <map>

/**
 * @brief 2Dコライダーコンポーネント
 */
class Collider2DComponent : public Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    Collider2DComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    ~Collider2DComponent();

    /**
     * @brief 物理ボディ取得
     * @return b2Bodyポインタ
     */
    class b2Body* GetBody() { return mpBody; }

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
     * @param pco 対象ボディ
     * @return 滞在中ならtrue
     */
    bool IsStayEx(class b2Body* pco) { return mIsStayEx[pco]; }

    /**
     * @brief 滞在状態設定
     * @param pco 対象ボディ
     * @param isStay 滞在中か
     */
    void SetIsStayEx(class b2Body* pco, bool isStay) { mIsStayEx[pco]= isStay; }

    /**
     * @brief 進入判定
     * @param pco 対象ボディ
     * @return 進入時true
     */
    bool IsEnter(class b2Body* pco) {
        return mCount[pco] == 0;
    }

    /**
     * @brief 滞在判定
     * @param pco 対象ボディ
     * @return 滞在時true
     */
    bool IsStay(class b2Body* pco) {
        return mCount[pco] > 0;
    }

    /**
     * @brief 離脱判定
     * @param pco 対象ボディ
     * @return 離脱時true
     */
    bool IsExit(class b2Body* pco) {
        return mCount[pco] > 0;
    }

    /**
     * @brief カウント加算
     * @param pco 対象ボディ
     */
    void IncCount(class b2Body* pco) { mCount[pco]++; }

    /**
     * @brief カウントクリア
     * @param pco 対象ボディ
     */
    void ClearCount(class b2Body* pco) { mCount[pco]= 0; }

    /**
     * @brief 中心座標取得
     * @return 中心座標
     */
    Vector3 GetCenter() { return mCenter; }

    /**
     * @brief 衝突オブジェクト初期化
     * @param center 中心座標
     * @param width 幅
     * @param height 高さ
     */
    void InitCollisionObject(const class Vector3& center, float width, float height);

protected:
    /**
     * @brief 物理ボディ
     */
    class b2Body* mpBody;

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
    std::map<class b2Body*, bool> mIsStayEx;

    /**
     * @brief カウントマップ
     */
    std::map<class b2Body*, int> mCount;
};
