// ----------------------------------------------------------------
// GameEngineJEC - ECS Hybrid Execution Infrastructure
// MovementSystem: TransformData/VelocityDataの一括更新System
// ----------------------------------------------------------------

#pragma once
#include "ComponentDataPool.h"
#include "TransformData.h"
#include "VelocityData.h"

/**
 * @file MovementSystem.h
 * @brief TransformDataとVelocityDataを用いた一括移動更新System
 *
 * CharacterMoveComponent::SetWalkDirection / SetAngularVelocity相当の
 * 積分処理を、Entity単位ではなくComponentDataPoolの密な配列に対して
 * 一括で行う。Actor/Componentとは独立しており、データのみを扱う
 * 純粋なロジック層（Systemはデータを保持しない）。
 */
class MovementSystem
{
public:
    MovementSystem() = default;

    /**
     * @brief TransformDataとVelocityDataの両方を持つEntityを対象に、
     *        位置・回転を一括更新する
     * @param transforms 位置・回転・スケールのComponentDataPool
     * @param velocities 線形速度・角速度のComponentDataPool
     * @param deltaTime 経過時間（秒）
     *
     * @note VelocityDataの両方を持つEntityのみが更新対象。
     *       片方だけ持つEntity（例: 静的なTransformのみ）は無視される。
     */
    void Update(ComponentDataPool<TransformData>& transforms,
                ComponentDataPool<VelocityData>& velocities,
                float deltaTime) const
    {
        // VelocityDataを基準に走査し、対応するTransformDataがあれば更新する。
        // （Velocity保持Entity数 <= Transform保持Entity数が一般的なため）
        auto& velocityDense = velocities.GetDense();
        auto& velocityEntities = velocities.GetDenseEntities();

        for (size_t i = 0; i < velocityDense.size(); ++i)
        {
            const Entity& entity = velocityEntities[i];
            if (!transforms.Has(entity))
            {
                continue;
            }

            const VelocityData& velocity = velocityDense[i];
            TransformData& transform = transforms.Get(entity);

            // 位置の積分（変位量 = 速度 * 経過時間）
            transform.Position += velocity.Linear * deltaTime;

            // 回転の積分（Angularは「軸 * 角速度(rad/s)」として扱う）
            float angularSpeed = velocity.Angular.Length();
            if (!Math::NearZero(angularSpeed))
            {
                Vector3 axis = Vector3::Normalize(velocity.Angular);
                Quaternion deltaRotation(axis, angularSpeed * deltaTime);
                transform.Rotation = Quaternion::Concatenate(transform.Rotation, deltaRotation);
                transform.Rotation.Normalize();
            }
        }
    }
};