// ----------------------------------------------------------------
// GameEngineJEC - ECS Hybrid Execution Infrastructure
// TransformData: Entityの位置・回転・スケールを表すComponentData
// ----------------------------------------------------------------

#pragma once
#include "JecMath.h"

/**
 * @file TransformData.h
 * @brief Entity用のTransformデータ定義（ECS ComponentData）
 *
 * Actor::mRootComponent(SceneComponent)が持つTransform情報の
 * データのみを抜き出した軽量版。ロジックは一切持たず、
 * System側（例: MovementSystem）からの一括更新対象となる。
 */
struct TransformData
{
    /// 位置
    Vector3 Position{ Vector3::Zero };
    /// 回転
    Quaternion Rotation{};
    /// スケール
    Vector3 Scale{ 1.0f, 1.0f, 1.0f };
};