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
#include <functional>
#include <vector>
#include <algorithm>
#include <cmath>

/**
 * @brief タイムライン補間カーブの種類
 */
enum class CurveType
{
    Linear,     ///< 線形補間
    EaseIn,     ///< イーズイン（加速）
    EaseOut,    ///< イーズアウト（減速）
    EaseInOut   ///< イーズインアウト（加速→減速）
};

/**
 * @brief float型キーフレーム
 */
struct KeyframeFloat
{
    float time;   ///< キーフレーム時刻（秒）
    float value;  ///< 値
};

/**
 * @brief Vector3型キーフレーム
 */
struct KeyframeVector3
{
    float time;    ///< キーフレーム時刻（秒）
    Vector3 value; ///< 値
};

/**
 * @brief タイムラインによる値補間コンポーネント
 */
class TimelineComponent : public Component
{
public:
    /// float値コールバック型
    using CallbackFloat = std::function<void(float value)>;
    /// Vector3値コールバック型
    using CallbackVector3 = std::function<void(const Vector3& value)>;

    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    TimelineComponent(Actor* owner, int updateOrder);

    /**
     * @brief 補間カーブの種類を設定
     * @param type カーブタイプ
     */
    void SetCurveType(CurveType type);

    /**
     * @brief float型キーフレームを追加
     * @param time 時刻
     * @param value 値
     */
    void AddKeyframe(float time, float value);

    /**
     * @brief Vector3型キーフレームを追加
     * @param time 時刻
     * @param value 値
     */
    void AddKeyframe(float time, const Vector3& value);

    /**
     * @brief float値コールバックを追加
     * @param callback コールバック
     */
    void AddCallback(const CallbackFloat& callback);

    /**
     * @brief Vector3値コールバックを追加
     * @param callback コールバック
     */
    void AddCallback(const CallbackVector3& callback);

    /**
     * @brief 全キーフレームをクリア
     */
    void ClearKeyframes();

    /**
     * @brief ループ再生を設定
     * @param looping ループする場合true
     */
    void SetLooping(bool looping);

    /**
     * @brief ループ再生かどうか取得
     * @return ループ再生ならtrue
     */
    bool IsLooping() const;

    /**
     * @brief 再生開始
     */
    void Play();

    /**
     * @brief 再生停止
     */
    void Stop();

    /**
     * @brief 経過時間をリセット
     */
    void Reset();

    /**
     * @brief 更新処理
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime) override;

    /**
     * @brief タイムライン全体の長さ（秒）を設定
     * @param duration 新しい長さ（秒）
     */
    void SetDuration(float duration);

private:
    /**
     * @brief float型キーフレームから値を補間
     * @param time 現在時刻
     * @return 補間値
     */
    float EvaluateFloat(float time) const;

    /**
     * @brief Vector3型キーフレームから値を補間
     * @param time 現在時刻
     * @return 補間値
     */
    Vector3 EvaluateVector3(float time) const;

    /**
     * @brief カーブタイプに応じた補間値変換
     * @param t 0～1の補間値
     * @return 変換後の補間値
     */
    float ApplyCurve(float t) const;

    /// タイムライン全体の長さ（秒）
    float mDuration;
    /// 現在の経過時間（秒）
    float mElapsed;
    /// ループ再生フラグ
    bool mLooping;
    /// 再生中フラグ
    bool mPlaying;
    /// 補間カーブの種類
    CurveType mCurveType;

    /// float型キーフレーム配列
    std::vector<KeyframeFloat> mKeyframesFloat;
    /// Vector3型キーフレーム配列
    std::vector<KeyframeVector3> mKeyframesVector3;
    /// float値コールバック配列
    std::vector<CallbackFloat> mCallbacksFloat;
    /// Vector3値コールバック配列
    std::vector<CallbackVector3> mCallbacksVector3;
};
