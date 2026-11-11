// ----------------------------------------------------------------
// GameEngineJEC - ECS Hybrid Execution Infrastructure
// ExecutionMode: Actor/Entityのどちらで実行するかを明示するモード
// ----------------------------------------------------------------

#pragma once

/**
 * @file ExecutionMode.h
 * @brief Actorの実行方式を明示的に指定するためのモード定義
 *
 * UnityのGameObject/MonoBehaviour + ECS(DOTS)ハイブリッド運用を参考に、
 * 自動判定ではなく利用者（アプリプログラマー）が明示的に指定する方式を採用する。
 * これにより、学習者がOOP/イベント駆動とデータ駆動の違いを意識しながら
 * 実装方式を選択できるようにする。
 */
enum class ExecutionMode
{
    /**
     * @brief 従来通りActor/Componentのみで動作する（デフォルト）
     * 個別ロジックが濃い、数が少ないオブジェクト向け
     * （例: プレイヤー、ボス、カメラ、UI）
     */
    ActorOnly,

    /**
     * @brief ActorとEntityを併用する
     * Actorとしての個別制御を残しつつ、データ部分をEntity/ComponentDataに
     * 紐付けてSystemによる一括更新の対象にする
     * （例: 大量の弾、モブ、パーティクル的挙動を持つが個別管理も必要なもの）
     */
    Hybrid,

    /**
     * @brief Entity/ComponentData/Systemのみで動作する
     * Actorを介さず、System側のバッチ処理のみで完結する
     * （例: 純粋なデータ駆動処理、大量かつ均質なオブジェクト群）
     */
    EntityOnly
};

/**
 * @brief ExecutionModeを文字列化する（デバッグ表示用）
 * @param mode 対象のExecutionMode
 * @return モード名の文字列
 */
inline const char* ToString(ExecutionMode mode)
{
    switch (mode)
    {
    case ExecutionMode::ActorOnly:  return "ActorOnly";
    case ExecutionMode::Hybrid:     return "Hybrid";
    case ExecutionMode::EntityOnly: return "EntityOnly";
    default:                        return "Unknown";
    }
}