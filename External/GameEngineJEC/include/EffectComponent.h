// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2021 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "SceneComponent.h"
#include <Effekseer.h>

/**
 * @brief エフェクト再生・管理用コンポーネント
 * Effekseerエフェクトのハンドルを保持し、アクターにエフェクトを付与する
 */
class EffectComponent : public SceneComponent
{
public:
	/**
	 * @brief コンストラクタ
	 * @param owner 所有アクター
	 * @param updateOrder 更新順序
	 * @param parent 親シーンコンポーネント（nullptr可）
	 */
	EffectComponent(class Actor* owner, int updateOrder = 100, SceneComponent* parent = nullptr);

	/**
	 * @brief デストラクタ
	 */
	~EffectComponent();

	/**
	 * @brief 毎フレーム更新処理
	 * @param deltaTime 経過時間
	 */
	void Update(float deltaTime) override;

	/**
	 * @brief ワールド行列更新時に呼ばれる
	 */
	void OnUpdateWorldTransform() override;

	/**
	 * @brief エフェクトハンドルを設定
	 * @param effect Effekseer::Handle型のエフェクトハンドル
	 */
	virtual void SetEffect(Effekseer::Handle effect) {
		mEffect = effect;
	}

	/**
	 * @brief エフェクトハンドルを取得
	 * @return Effekseer::Handle型のエフェクトハンドル
	 */
	Effekseer::Handle GetEffect() { return mEffect; }

protected:
	/**
	 * @brief Effekseerエフェクトのハンドル
	 */
	Effekseer::Handle mEffect;
};