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
TimeLineComponent::TimeLineComponent(Actor* owner, int updateOrder)
    : Component(owner, updateOrder)
    , mDuration(1.0f)
    , mElapsed(0.0f)
    , mLooping(false)
    , mPlaying(false)
{}

/**
 * @brief float型トラックを追加
 * @param name トラック名
 */
void TimeLineComponent::AddFloatTrack(const std::string& name) {
    mTracks[name] = TimeLineTrack{ TrackType::Float };
}

/**
 * @brief Vector3型トラックを追加
 * @param name トラック名
 */
void TimeLineComponent::AddVector3Track(const std::string& name) {
    mTracks[name] = TimeLineTrack{ TrackType::Vector3 };
}

/**
 * @brief float型トラックにキーフレームを追加
 * @param name トラック名
 * @param time 時刻
 * @param value 値
 */
void TimeLineComponent::AddKeyframeToFloatTrack(const std::string& name, float time, float value) {
    auto& track = mTracks[name];
    track.floatKeys.push_back({ time, value });
    std::sort(track.floatKeys.begin(), track.floatKeys.end(),
        [](const KeyframeFloat& a, const KeyframeFloat& b) { return a.time < b.time; });
    mDuration = std::max(mDuration, time);
}

/**
 * @brief Vector3型トラックにキーフレームを追加
 * @param name トラック名
 * @param time 時刻
 * @param value 値
 */
void TimeLineComponent::AddKeyframeToVector3Track(const std::string& name, float time, const Vector3& value) {
    auto& track = mTracks[name];
    track.vector3Keys.push_back({ time, value });
    std::sort(track.vector3Keys.begin(), track.vector3Keys.end(),
        [](const KeyframeVector3& a, const KeyframeVector3& b) { return a.time < b.time; });
    mDuration = std::max(mDuration, time);
}

/**
 * @brief float型トラックにコールバックを追加
 * @param name トラック名
 * @param cb コールバック
 */
void TimeLineComponent::AddCallbackToFloatTrack(const std::string& name, std::function<void(float)> cb) {
    mTracks[name].floatCallbacks.push_back(cb);
}

/**
 * @brief Vector3型トラックにコールバックを追加
 * @param name トラック名
 * @param cb コールバック
 */
void TimeLineComponent::AddCallbackToVector3Track(const std::string& name, std::function<void(const Vector3&)> cb) {
    mTracks[name].vector3Callbacks.push_back(cb);
}

/**
 * @brief トラックごとの補間カーブタイプを設定
 * @param name トラック名
 * @param type カーブタイプ
 */
void TimeLineComponent::SetCurveType(const std::string& name, CurveType type) {
    mTracks[name].curveType = type;
}

/**
 * @brief ループ再生を設定
 * @param looping ループする場合true
 */
void TimeLineComponent::SetLooping(bool looping) { mLooping = looping; }

/**
 * @brief ループ再生かどうか取得
 * @return ループ再生ならtrue
 */
bool TimeLineComponent::IsLooping() const { return mLooping; }

/**
 * @brief 再生開始
 */
void TimeLineComponent::Play() { mPlaying = true; mElapsed = 0.0f; }

/**
 * @brief 再生停止
 */
void TimeLineComponent::Stop() { mPlaying = false; }

/**
 * @brief 経過時間をリセット
 */
void TimeLineComponent::Reset() { mElapsed = 0.0f; }

/**
 * @brief 更新処理
 * @param deltaTime 経過時間
 */
void TimeLineComponent::Update(float deltaTime) {
    if (!mPlaying) return;
    mElapsed += deltaTime;
    if (mElapsed > mDuration) mElapsed = mDuration;

    for (auto& [name, track] : mTracks) {
        if (track.type == TrackType::Float && !track.floatKeys.empty()) {
            float value = EvaluateFloat(track, mElapsed);
            for (const auto& cb : track.floatCallbacks) cb(value);
        }
        if (track.type == TrackType::Vector3 && !track.vector3Keys.empty()) {
            Vector3 value = EvaluateVector3(track, mElapsed);
            for (const auto& cb : track.vector3Callbacks) cb(value);
        }
    }

    if (mElapsed >= mDuration) {
        if (mLooping) mElapsed = 0.0f;
        else mPlaying = false;
    }
}

/**
 * @brief float型トラックから値を補間
 * @param track 対象トラック
 * @param time 現在時刻
 * @return 補間値
 */
float TimeLineComponent::EvaluateFloat(const TimeLineTrack& track, float time) const {
    const auto& keys = track.floatKeys;
    if (keys.empty()) return 0.0f;
    if (time <= keys.front().time) return keys.front().value;
    if (time >= keys.back().time) return keys.back().value;
    for (size_t i = 1; i < keys.size(); ++i) {
        if (time < keys[i].time) {
            const auto& k0 = keys[i - 1];
            const auto& k1 = keys[i];
            float localT = (time - k0.time) / (k1.time - k0.time);
            localT = ApplyCurve(track.curveType, localT);
            return k0.value + (k1.value - k0.value) * localT;
        }
    }
    return keys.back().value;
}

/**
 * @brief Vector3型トラックから値を補間
 * @param track 対象トラック
 * @param time 現在時刻
 * @return 補間値
 */
Vector3 TimeLineComponent::EvaluateVector3(const TimeLineTrack& track, float time) const {
    const auto& keys = track.vector3Keys;
    if (keys.empty()) return Vector3::Zero;
    if (time <= keys.front().time) return keys.front().value;
    if (time >= keys.back().time) return keys.back().value;
    for (size_t i = 1; i < keys.size(); ++i) {
        if (time < keys[i].time) {
            const auto& k0 = keys[i - 1];
            const auto& k1 = keys[i];
            float localT = (time - k0.time) / (k1.time - k0.time);
            localT = ApplyCurve(track.curveType, localT);
            return k0.value + (k1.value - k0.value) * localT;
        }
    }
    return keys.back().value;
}

/**
 * @brief カーブタイプに応じた補間値変換
 * @param type カーブタイプ
 * @param t 0～1の補間値
 * @return 変換後の補間値
 */
float TimeLineComponent::ApplyCurve(CurveType type, float t) const {
    switch (type) {
    case CurveType::Linear: return t;
    case CurveType::EaseIn: return t * t;
    case CurveType::EaseOut: return t * (2 - t);
    case CurveType::EaseInOut: return t < 0.5f ? 2 * t * t : -1 + (4 - 2 * t) * t;
    default: return t;
    }
}

/**
 * @brief 指定したfloatトラックの現在値を取得
 * @param name トラック名
 * @return 現在値（トラックがなければ0.0f）
 */
float TimeLineComponent::GetFloatValue(const std::string& name) const {
    const auto& track = mTracks.find(name);
    if (track != mTracks.end() && track->second.type == TrackType::Float) {
        return EvaluateFloat(track->second, mElapsed);
    }
    return 0.0f;
}

/**
 * @brief 指定したVector3トラックの現在値を取得
 * @param name トラック名
 * @return 現在値（トラックがなければVector3::Zero）
 */
Vector3 TimeLineComponent::GetVector3Value(const std::string& name) const {
    const auto& track = mTracks.find(name);
    if (track != mTracks.end() && track->second.type == TrackType::Vector3) {
        return EvaluateVector3(track->second, mElapsed);
    }
    return Vector3::Zero;
}

/**
 * @brief タイムライン全体の長さ（秒）を設定
 * @param duration 新しい長さ（秒）
 */
void TimeLineComponent::SetDuration(float duration)
{
    mDuration = duration;
}
