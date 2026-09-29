// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "SceneComponent.h"
#include "JecMath.h"

/**
 * @brief カメラコンポーネント
 */
class CameraComponent : public SceneComponent
{
private:
    /**
     * @brief 注視対象アクター
     */
    const Actor* mpTargetLookActor;

    /**
     * @brief 手動でビュー行列が設定されており、UpdateAfterでの自動上書きを行わないかどうか
     */
    bool mIsManualView;


public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    CameraComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief 注視対象アクターを設定
     * @param target 注視アクター
     * @param up 上方向ベクトル
     */
    void SetTargetLookActor(const Actor* target, const Vector3& up = Vector3::UnitZ);

    /**
     * @brief 指定位置からターゲットを注視
     * @param pos カメラ位置
     * @param target 注視点
     * @param up 上方向ベクトル
     */
    void SetLookAt(const Vector3& pos, const Vector3& target, const Vector3& up = Vector3::UnitZ);

    /**
      * @brief 手動ビュー設定モードを解除し、UpdateAfterによる自動更新に戻す
      */
    void ClearManualView() { mIsManualView = false; }

    /**
     * @brief ビュー行列を設定
     * @param view ビュー行列
     */
    void SetViewMatrix(const Matrix4& view);

    /**
     * @brief 更新処理
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime) override;

    /**
     * @brief 更新後処理
     * @param deltaTime 経過時間
     */
    void UpdateAfter(float deltaTime) override;
};
