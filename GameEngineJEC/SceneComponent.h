// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"
#include "JecMath.h"
#include <algorithm>
#include <vector>
#include <cstddef>

/**
 * @brief シーン内の階層構造を持つコンポーネント
 */
class SceneComponent : public Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有するアクター
     * @param updateOrder 更新順序
     * @param parent 親コンポーネント
     */
    SceneComponent(class Actor* owner, int updateOrder = 100, class SceneComponent* parent = nullptr);

    /**
     * @brief デストラクタ
     */
    ~SceneComponent();

    /**
     * @brief ワールド変換行列を計算する
     * @param force 強制的に再計算するか
     */
    void ComputeWorldTransform(bool force = false);

    /**
     * @brief スケールを設定
     * @param scale スケール値
     */
    void SetScale(Vector3 scale);

    /**
     * @brief 位置を設定
     * @param pos 位置ベクトル
     */
    void SetPosition(Vector3 pos);

    /**
     * @brief 回転を設定
     * @param qt クォータニオン
     */
    void SetRotation(Quaternion qt);

    /**
     * @brief 指定方向に回転
     * @param forward 向きたい方向
     * @param up 上方向
     */
    void RotateToNewForward(const Vector3& forward, const Vector3& up = Vector3::UnitZ);
    void RotateToLookAt(const Vector3& from, const Vector3& to, const Vector3& up = Vector3::UnitZ);

    /**
     * @brief 指定したターゲットを見るように回転
     * @param target ターゲット位置
     * @param up 上方向
     */
    void LookAt(const Vector3& target, const Vector3& up = Vector3::UnitZ);

    /**
     * @brief ワールド変換行列を取得
     * @return ワールド変換行列
     */
    [[nodiscard]] const Matrix4& GetWorldTransform() const;

    /**
     * @brief スケールを取得
     * @return スケール値
     */
    [[nodiscard]] const Vector3& GetScale() const;

    /**
     * @brief 位置を取得
     * @return 位置ベクトル
     */
    [[nodiscard]] const Vector3& GetPosition() const;

    /**
     * @brief 回転を取得
     * @return クォータニオン
     */
    [[nodiscard]] const Quaternion& GetRotation() const;

    /**
     * @brief 親コンポーネントを設定
     * @param parent 親コンポーネント
     */
    void SetParent(class SceneComponent* parent = nullptr);

    /**
     * @brief 親コンポーネントをnullptrに設定
     */
    void SetParentNull();

    /**
     * @brief 親コンポーネントを取得
     * @return 親コンポーネント
     */
    [[nodiscard]] class SceneComponent* GetParent();

    /**
     * @brief 親コンポーネントをクリア
     */
    void ClearParent();

    /**
     * @brief 子コンポーネントを追加
     * @param child 追加する子
     */
    void AddChild(SceneComponent* child);

    /**
     * @brief 子コンポーネントを削除
     * @param child 削除する子
     */
    void DeleteChild(SceneComponent* child);

    /**
     * @brief 全ての子コンポーネントをクリア
     */
    void ClearChilds();

    /**
     * @brief 子コンポーネント一覧を取得
     * @return 子コンポーネントの配列
     */
    [[nodiscard]] std::vector<SceneComponent*> GetChilds() const;

protected:
    /**
     * @brief 親コンポーネント
     */
    SceneComponent* mParent{ nullptr };

    /**
     * @brief 子コンポーネントの配列
     */
    std::vector<SceneComponent*> mChilds{};

    /**
     * @brief ワールド行列再計算フラグ
     */
    bool mRecomputeWorldTransform{ true };

    /**
     * @brief ワールド変換行列
     */
    Matrix4 mWorldTransform{};

    /**
     * @brief 位置ベクトル
     */
    Vector3 mPosition{};

    /**
     * @brief 回転（クォータニオン）
     */
    Quaternion mRotation{};

    /**
     * @brief スケール
     */
    Vector3 mScale{ 1.0f, 1.0f, 1.0f };
};
