// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "TimeLineComponent.h"

/**
 * @brief コンストラクタ
 * @param owner 所有アクター
 * @param updateOrder 更新順序
 */
TimelineComponent::TimelineComponent(Actor* owner, int updateOrder)
    : Component(owner, updateOrder)
    , mDuration(1.0f)
    , mElapsed(0.0f)
    , mLooping(false)
    , mPlaying(false)
    , mCurveType(CurveType::Linear)
{
}

/**
 * @brief 補間カーブの種類を設定
 * @param type カーブタイプ
 */
void TimelineComponent::SetCurveType(CurveType type)
{
    mCurveType = type;
}

/**
 * @brief float型キーフレームを追加
 * @param time 時刻
 * @param value 値
 */
void TimelineComponent::AddKeyframe(float time, float value)
{
    mKeyframesFloat.push_back({ time, value });
    std::sort(mKeyframesFloat.begin(), mKeyframesFloat.end(),
        [](const KeyframeFloat& a, const KeyframeFloat& b) { return a.time < b.time; });
    if (!mKeyframesFloat.empty())
        mDuration = std::max(mDuration, mKeyframesFloat.back().time);
}

/**
 * @brief Vector3型キーフレームを追加
 * @param time 時刻
 * @param value 値
 */
void TimelineComponent::AddKeyframe(float time, const Vector3& value)
{
    mKeyframesVector3.push_back({ time, value });
    std::sort(mKeyframesVector3.begin(), mKeyframesVector3.end(),
        [](const KeyframeVector3& a, const KeyframeVector3& b) { return a.time < b.time; });
    if (!mKeyframesVector3.empty())
        mDuration = std::max(mDuration, mKeyframesVector3.back().time);
}

/**
 * @brief float値コールバックを追加
 * @param callback コールバック
 */
void TimelineComponent::AddCallback(const CallbackFloat& callback)
{
    mCallbacksFloat.push_back(callback);
}

/**
 * @brief Vector3値コールバックを追加
 * @param callback コールバック
 */
void TimelineComponent::AddCallback(const CallbackVector3& callback)
{
    mCallbacksVector3.push_back(callback);
}

/**
 * @brief 全キーフレームをクリア
 */
void TimelineComponent::ClearKeyframes()
{
    mKeyframesFloat.clear();
    mKeyframesVector3.clear();
    mDuration = 1.0f;
}

/**
 * @brief ループ再生を設定
 * @param looping ループする場合true
 */
void TimelineComponent::SetLooping(bool looping)
{
    mLooping = looping;
}

/**
 * @brief ループ再生かどうか取得
 * @return ループ再生ならtrue
 */
bool TimelineComponent::IsLooping() const
{
    return mLooping;
}

/**
 * @brief 再生開始
 */
void TimelineComponent::Play()
{
    mPlaying = true;
    mElapsed = 0.0f;
}

/**
 * @brief 再生停止
 */
void TimelineComponent::Stop()
{
    mPlaying = false;
}

/**
 * @brief 経過時間をリセット
 */
void TimelineComponent::Reset()
{
    mElapsed = 0.0f;
}

/**
 * @brief 更新処理
 * @param deltaTime 経過時間
 */
void TimelineComponent::Update(float deltaTime)
{
    if (!mPlaying) return;

    mElapsed += deltaTime;
    if (mElapsed > mDuration) mElapsed = mDuration;

    if (!mKeyframesFloat.empty()) {
        float value = EvaluateFloat(mElapsed);
        for (const auto& cb : mCallbacksFloat)
            cb(value);
    }
    if (!mKeyframesVector3.empty()) {
        Vector3 value = EvaluateVector3(mElapsed);
        for (const auto& cb : mCallbacksVector3)
            cb(value);
    }

    if (mElapsed >= mDuration)
    {
        if (mLooping) {
            mElapsed = 0.0f;
        }
        else {
            mPlaying = false;
        }
    }
}

/**
 * @brief float型キーフレームから値を補間
 * @param time 現在時刻
 * @return 補間値
 */
float TimelineComponent::EvaluateFloat(float time) const
{
    if (mKeyframesFloat.empty()) return 0.0f;
    if (time <= mKeyframesFloat.front().time) return mKeyframesFloat.front().value;
    if (time >= mKeyframesFloat.back().time) return mKeyframesFloat.back().value;

    for (size_t i = 1; i < mKeyframesFloat.size(); ++i)
    {
        if (time < mKeyframesFloat[i].time)
        {
            const auto& k0 = mKeyframesFloat[i - 1];
            const auto& k1 = mKeyframesFloat[i];
            float localT = (time - k0.time) / (k1.time - k0.time);
            localT = ApplyCurve(localT);
            return k0.value + (k1.value - k0.value) * localT;
        }
    }
    return mKeyframesFloat.back().value;
}

/**
 * @brief Vector3型キーフレームから値を補間
 * @param time 現在時刻
 * @return 補間値
 */
Vector3 TimelineComponent::EvaluateVector3(float time) const
{
    if (mKeyframesVector3.empty()) return Vector3::Zero;
    if (time <= mKeyframesVector3.front().time) return mKeyframesVector3.front().value;
    if (time >= mKeyframesVector3.back().time) return mKeyframesVector3.back().value;

    for (size_t i = 1; i < mKeyframesVector3.size(); ++i)
    {
        if (time < mKeyframesVector3[i].time)
        {
            const auto& k0 = mKeyframesVector3[i - 1];
            const auto& k1 = mKeyframesVector3[i];
            float localT = (time - k0.time) / (k1.time - k0.time);
            localT = ApplyCurve(localT);
            return k0.value + (k1.value - k0.value) * localT;
        }
    }
    return mKeyframesVector3.back().value;
}

/**
 * @brief カーブタイプに応じた補間値変換
 * @param t 0～1の補間値
 * @return 変換後の補間値
 */
float TimelineComponent::ApplyCurve(float t) const
{
    switch (mCurveType)
    {
    case CurveType::Linear:
        return t;
    case CurveType::EaseIn:
        return t * t;
    case CurveType::EaseOut:
        return t * (2 - t);
    case CurveType::EaseInOut:
        return t < 0.5f ? 2 * t * t : -1 + (4 - 2 * t) * t;
    default:
        return t;
    }
}

/**
 * @brief 再生時間を設定
 * @param duration 再生時間
 */
void TimelineComponent::SetDuration(float duration)
{
    mDuration = duration;
}
