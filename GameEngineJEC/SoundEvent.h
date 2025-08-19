// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <string>
#include "JecMath.h"

/**
 * @brief サウンドイベント管理クラス
 */
class SoundEvent
{
public:
    /**
     * @brief デフォルトコンストラクタ
     */
    SoundEvent();

    /**
     * @brief 有効なFMODイベントか判定
     * @return 有効ならtrue
     */
    bool IsValid();

    /**
     * @brief イベントを最初から再生
     */
    void Restart();

    /**
     * @brief イベントを停止
     * @param allowFadeOut フェードアウト許可
     */
    void Stop(bool allowFadeOut = true);

    /**
     * @brief 一時停止設定
     * @param pause 一時停止するか
     */
    void SetPaused(bool pause);

    /**
     * @brief ボリューム設定
     * @param value ボリューム値
     */
    void SetVolume(float value);

    /**
     * @brief ピッチ設定
     * @param value ピッチ値
     */
    void SetPitch(float value);

    /**
     * @brief パラメータ設定
     * @param name パラメータ名
     * @param value 値
     */
    void SetParameter(const std::string& name, float value);

    /**
     * @brief 一時停止状態取得
     * @return 一時停止中ならtrue
     */
    bool GetPaused() const;

    /**
     * @brief ボリューム取得
     * @return ボリューム値
     */
    float GetVolume() const;

    /**
     * @brief ピッチ取得
     * @return ピッチ値
     */
    float GetPitch() const;

    /**
     * @brief パラメータ取得
     * @param name パラメータ名
     * @return 値
     */
    float GetParameter(const std::string& name);

    /**
     * @brief 3Dイベントか判定
     * @return 3Dならtrue
     */
    bool Is3D() const;

    /**
     * @brief 3D属性設定
     * @param worldTrans ワールド変換
     */
    void Set3DAttributes(const Matrix4& worldTrans);

protected:
    /**
     * @brief AudioSystemのみがアクセス可能なコンストラクタ
     */
    friend class AudioSystem;
    SoundEvent(class AudioSystem* system, unsigned int id);

private:
    /**
     * @brief オーディオシステム
     */
    class AudioSystem* mSystem{nullptr};
    /**
     * @brief イベントID
     */
    unsigned int mID{0};
};
