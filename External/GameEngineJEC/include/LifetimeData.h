// ----------------------------------------------------------------
// GameEngineJEC - ECS Hybrid Execution Infrastructure
// LifetimeData: Entityの寿命を表すComponentData
// ----------------------------------------------------------------

#pragma once

/**
 * @file LifetimeData.h
 * @brief Entity用のLifetimeデータ定義（ECS ComponentData）
 *
 * SelfKillTimerComponent相当の「残り寿命」をデータとしてのみ保持する。
 * 0以下になったEntityの破棄判定はSystem側（例: LifetimeSystem）が担う。
 */
struct LifetimeData
{
    /// 残り寿命（秒）。0以下になったら破棄対象とみなす
    float RemainingSeconds{ 0.0f };

    /**
     * @brief 寿命が尽きているかどうか
     * @return 尽きていればtrue
     */
    [[nodiscard]] bool IsExpired() const { return RemainingSeconds <= 0.0f; }
};