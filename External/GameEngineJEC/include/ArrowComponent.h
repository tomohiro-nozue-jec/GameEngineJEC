// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "MeshComponent.h"
#include "JecMath.h"
#include <cstddef>

/**
 * @brief 矢印描画用コンポーネント
 */
class ArrowComponent : public MeshComponent
{
public:
	/**
	 * @brief コンストラクタ
	 * @param owner アクターインスタンスのポインタ
	 * @param updateOrder 更新処理の優先順位
	 * @param parent 親コンポーネント
	 */
	ArrowComponent(class Actor* owner, int updateOrder = 100, SceneComponent* parent = nullptr);

	/**
	 * @brief デストラクタ
	 */
	~ArrowComponent() override = default;

	/**
	 * @brief 開始処理
	 */
	void Start() override;

protected:
	// メンバ変数なし
};
