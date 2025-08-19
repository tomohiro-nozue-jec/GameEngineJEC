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
#include "BulletDynamics\Dynamics\btActionInterface.h"

/**
 * @brief 剛体物理挙動を管理するコンポーネント
 * Bullet PhysicsのbtRigidBodyをラップし、アクターに物理挙動を付与する
 */
class RigidBodyComponent : public Component, public btActionInterface
{
public:
	/**
	 * @brief コンストラクタ
	 * @param owner 所有アクター
	 * @param updateOrder 更新順序
	 */
	RigidBodyComponent(class Actor* owner, int updateOrder = 100);

	/**
	 * @brief デストラクタ
	 */
	~RigidBodyComponent();

	/**
	 * @brief btRigidBodyインスタンス取得
	 * @return btRigidBodyポインタ
	 */
	class btRigidBody* GetRigitBody();

	/**
	 * @brief 初期化処理
	 * ColliderComponentから形状・物理パラメータを取得し、btRigidBodyを生成
	 */
	void Start() override;

	/**
	 * @brief 毎フレーム更新
	 * @param deltaTime 経過時間
	 */
	void Update(float deltaTime) override;

	/**
	 * @brief 剛体の線形移動可能軸を設定
	 * @param vec 各軸の有効/無効 (1.0:有効, 0.0:無効)
	 */
	void SetLinearFactor(const Vector3& vec);

	/**
	 * @brief 剛体の回転可能軸を設定
	 * @param vec 各軸の有効/無効 (1.0:有効, 0.0:無効)
	 */
	void SetAngularFactor(const Vector3& vec);

	/**
	 * @brief 重力加速度ベクトルを設定
	 * @param vec 重力ベクトル
	 */
	void SetGravity(const Vector3& vec);

	/**
	 * @brief 質量を設定
	 * @param mass 質量
	 */
	void SetMass(float mass) { mMass = mass; }

	/**
	 * @brief 指定位置に力を加える
	 * @param force 力ベクトル
	 * @param pos 力を加える位置（ワールド座標）
	 */
	void ApplyForce(const Vector3& force, const Vector3& pos = Vector3::Zero);

	/**
	 * @brief 剛体の中心にインパルス（瞬間的な力）を加える
	 * @param force インパルスベクトル
	 */
	void ApplyCentralImpulse(const Vector3& force);

	/**
	 * @brief 線形速度を設定
	 * @param vec 速度ベクトル
	 */
	void SetLinearVelocity(const Vector3& vec);

	/**
	 * @brief Bullet物理ワールドのアクション更新
	 * @param collisionWorld 衝突ワールド
	 * @param deltaTimeStep 経過時間
	 */
	void updateAction(class btCollisionWorld* collisionWorld, btScalar deltaTimeStep) override;

	/**
	 * @brief デバッグ描画（未使用）
	 * @param debugDrawer デバッグ描画インターフェース
	 */
	void debugDraw(btIDebugDraw* debugDrawer) override {}

private:
	/**
	 * @brief Bullet剛体インスタンス
	 */
	class btRigidBody* mpRigitBody;

	/**
	 * @brief Bulletモーションステート
	 */
	class btDefaultMotionState* mpMyMotionState;

	/**
	 * @brief 剛体の中心オフセット
	 */
	Vector3 mCenter;

	/**
	 * @brief 剛体の質量
	 */
	float mMass;

	/**
	 * @brief 線形移動可能軸
	 */
	Vector3 mLinearFactor;

	/**
	 * @brief 回転可能軸
	 */
	Vector3 mAngularFactor;

	/**
	 * @brief 重力加速度ベクトル
	 */
	Vector3 mGravity;

	/**
	 * @brief 加える力ベクトル
	 */
	Vector3 mForce;

	/**
	 * @brief 力を加える位置
	 */
	Vector3 mForcePos;

	/**
	 * @brief 線形速度ベクトル
	 */
	Vector3 mLinearVelocity;
};