// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "SceneComponent.h"
#include "JecMath.h"

/**
 * @brief ターゲットを一定距離から追従し、障害物との衝突時にアーム長を自動短縮するコンポーネント
 *        自身は「アームの根本（ソケット）」を表し、オーナーからの固定オフセットとして
 *        通常のSceneComponent::SetPosition()/SetRotation()で位置・向きを設定する。
 *        「アームの先端（カメラの設置点）」は内部で保持する子コンポーネント(GetArmEndComponent())
 *        として提供し、CameraComponentはこちらに子としてアタッチして使用する。
 */
class SpringArmComponent : public SceneComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    SpringArmComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief 更新後処理（アーム先端コンポーネントの位置を計算し反映する）
     * @param deltaTime 経過時間
     */
    void UpdateAfter(float deltaTime) override;

    /**
     * @brief アームの目標長さを設定
     * @param length アーム長（0以上を指定）
     */
    void SetArmLength(float length) { mArmLength = Math::Max(0.0f, length); }

    /**
     * @brief アームの目標長さを取得
     * @return アーム長
     */
    [[nodiscard]] float GetArmLength() const { return mArmLength; }

    /**
     * @brief アームの先端（カメラの設置点）を表すコンポーネントを取得。
     *        CameraComponentはこのコンポーネントの子としてアタッチすること。
     * @return アーム先端コンポーネント
     */
    [[nodiscard]] SceneComponent* GetArmEndComponent() const { return mArmEndComponent; }

    /**
     * @brief 衝突判定の有効/無効を設定
     * @param enabled trueで衝突判定を行う
     */
    void SetCollisionEnabled(bool enabled) { mCollisionEnabled = enabled; }

    /**
     * @brief 衝突時にカメラ位置を押し戻す際の余白距離を設定
     * @param margin 余白距離
     */
    void SetCollisionMargin(float margin) { mCollisionMargin = margin; }

    /**
     * @brief バネ定数を一括設定（水平・垂直）
     * @param k バネ定数
     */
    void SetSpringConstant(float k)
    {
        float clamped = Math::Max(0.0f, k);
        mSpringConstantHorizontal = clamped;
        mSpringConstantVertical = clamped;
    }

    /**
     * @brief 水平方向(X/Y)のバネ定数を設定
     * @param k バネ定数
     */
    void SetSpringConstantHorizontal(float k) { mSpringConstantHorizontal = Math::Max(0.0f, k); }

    /**
     * @brief 垂直方向(Z)のバネ定数を設定
     * @param k バネ定数
     */
    void SetSpringConstantVertical(float k) { mSpringConstantVertical = Math::Max(0.0f, k); }

private:
    /**
     * @brief アームの理想位置（衝突考慮前、ワールド座標）を計算
     * @param pivot 注視基準点（アームの根本＝自身のワールド位置）
     * @param armForward アームが伸びる方向
     * @return 理想のアーム先端位置（ワールド座標）
     */
    [[nodiscard]] Vector3 ComputeDesiredArmEndPos(const Vector3& pivot, const Vector3& armForward) const;

    /**
     * @brief Bulletでレイキャストし、衝突がある場合はアーム長を縮める
     * @param pivot アームの根本位置（ワールド座標）
     * @param desiredPos 衝突考慮前の理想位置（ワールド座標）
     * @return 衝突考慮後のアーム先端位置（ワールド座標）
     */
    [[nodiscard]] Vector3 ResolveCollision(const Vector3& pivot, const Vector3& desiredPos) const;

    /**
     * @brief アームの先端（カメラの設置点）を表す子コンポーネント
     *        CameraComponentはこのコンポーネントにアタッチされる想定
     */
    SceneComponent* mArmEndComponent{ nullptr };

    /**
     * @brief アームの目標長さ
     */
    float mArmLength{ 300.0f };

    /**
     * @brief 衝突判定の有効/無効
     */
    bool mCollisionEnabled{ true };

    /**
     * @brief 衝突時の余白距離
     */
    float mCollisionMargin{ 10.0f };

    /**
     * @brief バネによる滑らかな追従のための現在位置（ワールド座標）
     */
    Vector3 mActualPos{ Vector3::Zero };

    /**
     * @brief バネの速度
     */
    Vector3 mVelocity{ Vector3::Zero };

    /**
     * @brief バネ定数（水平方向 X/Y）
     */
    float mSpringConstantHorizontal{ 128.0f };

    /**
     * @brief バネ定数（垂直方向 Z）
     */
    float mSpringConstantVertical{ 64.0f };

    /**
     * @brief mActualPos初期化済みフラグ
     */
    bool mHasValidActualPos{ false };
};