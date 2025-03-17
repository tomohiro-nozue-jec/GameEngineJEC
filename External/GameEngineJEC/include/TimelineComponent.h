#pragma once
#include "Component.h"
#include <functional>

namespace Timeline
{
    // タイムラインの方向を表す列挙型
    enum class TimelineDirection
    {
        Forward, // 前進
        Backward // 後退
    };

    enum class InterpMode
    {
		Linear,    // 線形補間
        Constant,  // 定数
		Cubic,     // 3次補間
        None       // 補間なし
	};

    // タイムラインのイベントを表す構造体
    struct TimelineEvent
    {
        // イベントの時間
        float Time;

        // イベントの関数
        std::function<void()> EventFunc;
    };

    // タイムラインのフロートトラックを表す構造体
    struct TimelineFloatTrack
    {
        // トラックの名前
        std::string TrackName;

        // トラックのキーフレーム
        std::vector<float> Keyframes;

        // トラックの補間方法
        InterpMode InterpMode;

        // トラックの値のデリゲート
        std::function<void(float)> ValueDelegate;
    };

    // タイムラインのベクタートラックを表す構造体
    // フロートトラックと同じだが、floatの代わりにFVectorを使う
    struct TimelineVectorTrack
    {
        // トラックの名前
        std::string TrackName;

        // トラックのキーフレーム
        std::vector<Vector3> Keyframes;

        // トラックの補間方法
        InterpMode InterpMode;

        // トラックの値のデリゲート
        std::function<void(Vector3)> ValueDelegate;
    };

    // タイムラインのカラートラックを表す構造体
    // フロートトラックと同じだが、floatの代わりにFLinearColorを使う
    struct TimelineColorTrack
    {
        // トラックの名前
        std::string TrackName;

        // トラックのキーフレーム
        std::vector<Vector3> Keyframes;

        // トラックの補間方法
        InterpMode InterpMode;

        // トラックの値のデリゲート
        std::function<void(Vector3)> ValueDelegate;
    };
}

class TimelineComponent : public Component
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] owner アクターインスタンスのポインタ
	* @param[in] updateOrder 更新処理の優先順位
	*/
	TimelineComponent(class Actor* owner, int updateOrder = 100);

	/**
	* デストラクタ
	*
	*/
	virtual ~TimelineComponent();

	/**
	* 初回処理
	*
	*/
	void Start() override;

	/**
	* 更新処理
	*
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*/
	void Update(float deltaTime) override;

	/**
	* 更新後処理
	*
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*/
	void UpdateAfter(float deltaTime) override;

    // タイムラインを現在の時間から再生する関数
    void Play();

    // タイムラインを開始時間から再生する関数
    void PlayFromStart();

    // タイムラインを現在の時間で停止する関数
    void Stop();

    // タイムラインを現在の時間から逆再生する関数
    void Reverse();

    // タイムラインを終了時間から逆再生する関数
    void ReverseFromEnd();

    // タイムラインの新しい時間を設定する関数
    void SetNewTime(float NewTime);

    // タイムラインの現在の時間を取得する関数
    float GetTime() const;

    // タイムラインの現在の方向を取得する関数
    Timeline::TimelineDirection GetDirection() const;

    // タイムラインに新しいイベントを追加する関数
    void AddEvent(float Time, std::function<void()> EventFunc);

    // タイムラインに新しいフロートトラックを追加する関数
    void AddFloatTrack(std::string TrackName, std::vector<float> Keyframes, Timeline::InterpMode InterpMode, std::function<void(float)> ValueDelegate);

    // タイムラインに新しいベクタートラックを追加する関数
    void AddVectorTrack(std::string TrackName, std::vector<Vector3> Keyframes, Timeline::InterpMode InterpMode, std::function<void(Vector3)> ValueDelegate);

    // タイムラインから既存のイベントを削除する関数
    void RemoveEvent(float Time);

    // タイムラインから既存のトラックを削除する関数
    void RemoveTrack(std::string TrackName);

    // タイムラインからすべてのイベントとトラックを削除する関数
    void Clear();

    // タイムラインの長さ（秒）
    float Duration;

    // タイムラインのループ回数（-1で無限ループ）
    int LoopCount;

    // タイムラインの再生速度（1.0で通常速度）
    float PlayRate;

    // タイムラインの更新イベント
    std::function<void()> OnUpdate;

    // タイムラインの終了イベント
    std::function<void()> OnFinished;


private:
    // タイムラインの現在の時間
    float CurrentTime;

    // タイムラインの現在の方向
    Timeline::TimelineDirection CurrentDirection;

    // タイムラインの現在のループ回数
    int CurrentLoopCount;

    // タイムラインの再生中かどうか
    bool bIsPlaying;

    // タイムラインのピンポン再生かどうか
    bool bIsPingPong;

    // タイムラインのイベントの配列
    std::vector<Timeline::TimelineEvent> Events;

    // タイムラインのフロートトラックのマップ
    std::unordered_map<std::string, Timeline::TimelineFloatTrack> FloatTracks;

    // タイムラインのベクタートラックのマップ
    std::unordered_map<std::string, Timeline::TimelineVectorTrack> VectorTracks;

    // タイムラインの値とイベントを更新する関数
    void UpdateTimeline();

    // キーフレーム間で値を補間する関数
    template<typename T>
    T GetInterpolatedValue(std::vector<T> Keyframes, Timeline::InterpMode InterpMode, float Time);
};
