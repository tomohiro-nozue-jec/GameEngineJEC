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
#include <string>
#include <unordered_map>
#include <vector>
#include <functional>
#include <algorithm>
#include <cmath>

/**
 * @brief 補間カーブの種類
 */
enum class CurveType {
    Linear,     ///< 線形補間
    EaseIn,     ///< イーズイン（加速）
    EaseOut,    ///< イーズアウト（減速）
    EaseInOut   ///< イーズインアウト（加速→減速）
};

/**
 * @brief トラック種別
 */
enum class TrackType {
    Float,      ///< float型トラック
    Vector3     ///< Vector3型トラック
};

/**
 * @brief float型キーフレーム
 */
struct KeyframeFloat {
    float time;   ///< キーフレーム時刻（秒）
    float value;  ///< 値
};

/**
 * @brief Vector3型キーフレーム
 */
struct KeyframeVector3 {
    float time;    ///< キーフレーム時刻（秒）
    Vector3 value; ///< 値
};

/**
 * @brief タイムラインの各トラック情報
 */
struct TimeLineTrack {
    TrackType type;    ///< トラック種別
    std::vector<KeyframeFloat> floatKeys; ///< float型キーフレーム配列
    std::vector<KeyframeVector3> vector3Keys; ///< Vector3型キーフレーム配列
    std::vector<std::function<void(float)>> floatCallbacks; ///< float値コールバック配列
    std::vector<std::function<void(const Vector3&)>> vector3Callbacks; ///< Vector3値コールバック配列
    CurveType curveType = CurveType::Linear; ///< 補間カーブの種類
};

/**
 * @brief 複数トラック対応タイムラインコンポーネント
 */
class TimeLineComponent : public Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    TimeLineComponent(Actor* owner, int updateOrder);

    /**
     * @brief float型トラックを追加
     * @param name トラック名
     */
    void AddFloatTrack(const std::string& name);

    /**
     * @brief Vector3型トラックを追加
     * @param name トラック名
     */
    void AddVector3Track(const std::string& name);

    /**
     * @brief float型トラックにキーフレームを追加
     * @param name トラック名
     * @param time 時刻
     * @param value 値
     */
    void AddKeyframeToFloatTrack(const std::string& name, float time, float value);

    /**
     * @brief Vector3型トラックにキーフレームを追加
     * @param name トラック名
     * @param time 時刻
     * @param value 値
     */
    void AddKeyframeToVector3Track(const std::string& name, float time, const Vector3& value);

    /**
     * @brief float型トラックにコールバックを追加
     * @param name トラック名
     * @param cb コールバック
     */
    void AddCallbackToFloatTrack(const std::string& name, std::function<void(float)> cb);

    /**
     * @brief Vector3型トラックにコールバックを追加
     * @param name トラック名
     * @param cb コールバック
     */
    void AddCallbackToVector3Track(const std::string& name, std::function<void(const Vector3&)> cb);

    /**
     * @brief トラックごとの補間カーブタイプを設定
     * @param name トラック名
     * @param type カーブタイプ
     */
    void SetCurveType(const std::string& name, CurveType type);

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
     * @brief 指定したfloatトラックの現在値を取得
     * @param name トラック名
     * @return 現在値（トラックがなければ0.0f）
     */
    float GetFloatValue(const std::string& name) const;

    /**
     * @brief 指定したVector3トラックの現在値を取得
     * @param name トラック名
     * @return 現在値（トラックがなければVector3::Zero）
     */
    Vector3 GetVector3Value(const std::string& name) const;

    /**
     * @brief タイムライン全体の長さ（秒）を設定
     * @param duration 新しい長さ（秒）
     */
    void SetDuration(float duration);

private:
    /**
     * @brief float型トラックから値を補間
     * @param track 対象トラック
     * @param time 現在時刻
     * @return 補間値
     */
    float EvaluateFloat(const TimeLineTrack& track, float time) const;

    /**
     * @brief Vector3型トラックから値を補間
     * @param track 対象トラック
     * @param time 現在時刻
     * @return 補間値
     */
    Vector3 EvaluateVector3(const TimeLineTrack& track, float time) const;

    /**
     * @brief カーブタイプに応じた補間値変換
     * @param type カーブタイプ
     * @param t 0～1の補間値
     * @return 変換後の補間値
     */
    float ApplyCurve(CurveType type, float t) const;

    /**
     * @brief タイムライン全体の長さ（秒）
     */
    float mDuration;

    /**
     * @brief 現在の経過時間（秒）
     */
    float mElapsed;

    /**
     * @brief ループ再生フラグ
     */
    bool mLooping;

    /**
     * @brief 再生中フラグ
     */
    bool mPlaying;

    /**
     * @brief 名前付きトラック管理
     */
    std::unordered_map<std::string, TimeLineTrack> mTracks;
};
