// ----------------------------------------------------------------
// GameEngineJEC - ECS Hybrid Execution Infrastructure
// VelocityData: Entityの速度・角速度を表すComponentData
// ----------------------------------------------------------------

#pragma once
#include "JecMath.h"

/**
 * @file VelocityData.h
 * @brief Entity用のVelocityデータ定義（ECS ComponentData）
 *
 * CharacterMoveComponent::SetWalkDirection / SetAngularVelocity 相当の
 * 「移動量・角速度」をデータとしてのみ保持する。
 * 実際の積分処理（Position += Linear * dt 等）はSystem側が担う。
 */
struct VelocityData
{
    /// 線形速度（単位: /秒）
    Vector3 Linear{ Vector3::Zero };
    /// 角速度（ラジアン/秒）
    Vector3 Angular{ Vector3::Zero };
};