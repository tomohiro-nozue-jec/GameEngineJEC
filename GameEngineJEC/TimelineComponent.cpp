#include "Actor.h"
#include "Game.h"
#include "TimelineComponent.h"
#include <algorithm>

using namespace Timeline;

//コンストラクタ
TimelineComponent::TimelineComponent(Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
{
}

//デストラクタ
TimelineComponent::~TimelineComponent()
{
}

//初回処理
void TimelineComponent::Start()
{
}

//更新処理
void TimelineComponent::Update(float deltaTime)
{
    // タイムラインが再生中なら
    if (bIsPlaying)
    {
        // 現在の時間を方向と再生速度に応じて更新する
        if (CurrentDirection == TimelineDirection::Forward)
        {
            CurrentTime += deltaTime * PlayRate;
        }
        else
        {
            CurrentTime -= deltaTime * PlayRate;
        }

        // 現在の時間を0と長さの間に制限する
        CurrentTime = std::clamp(CurrentTime, 0.0f, Duration);

        // タイムラインの値とイベントを更新する
        UpdateTimeline();

        // タイムラインが終了または開始に達したら
        if (CurrentTime == Duration || CurrentTime == 0.0f)
        {
            // ループ回数が無限またはまだ達していなければ
            if (LoopCount == -1 || CurrentLoopCount < LoopCount)
            {
                // 現在のループ回数を増やす
                CurrentLoopCount++;

                // タイムラインがピンポン再生なら
                if (bIsPingPong)
                {
                    // 方向を反転する
                    Reverse();
                }
                else
                {
                    // 現在の時間を方向に応じて開始または終了に戻す
                    if (CurrentDirection == TimelineDirection::Forward)
                    {
                        CurrentTime = 0.0f;
                    }
                    else
                    {
                        CurrentTime = Duration;
                    }
                }
            }
            else
            {
                // タイムラインを停止する
                Stop();

                // 終了イベントを呼ぶ
                if (OnFinished)
                {
                    OnFinished();
                }
            }
        }
    }
}

//更新後処理
void TimelineComponent::UpdateAfter(float deltaTime)
{
}

// タイムラインを現在の時間から再生する関数
void TimelineComponent::Play()
{
    // 再生中フラグを真にする
    bIsPlaying = true;

    // 方向を前進にする
    CurrentDirection = TimelineDirection::Forward;
}

// タイムラインを開始時間から再生する関数
void TimelineComponent::PlayFromStart()
{
    // 現在の時間を0にする
    CurrentTime = 0.0f;

    // タイムラインを再生する
    Play();
}

// タイムラインを現在の時間で停止する関数
void TimelineComponent::Stop()
{
    // 再生中フラグを偽にする
    bIsPlaying = false;
}

// タイムラインを現在の時間から逆再生する関数
void TimelineComponent::Reverse()
{
    // 再生中フラグを真にする
    bIsPlaying = true;

    // 方向を後退にする
    CurrentDirection = TimelineDirection::Backward;
}

// タイムラインを終了時間から逆再生する関数
void TimelineComponent::ReverseFromEnd()
{
    // 現在の時間を長さにする
    CurrentTime = Duration;

    // タイムラインを逆再生する
    Reverse();
}

// タイムラインの新しい時間を設定する関数
void TimelineComponent::SetNewTime(float NewTime)
{
    // 新しい時間を0と長さの間に制限する
    NewTime = std::clamp(NewTime, 0.0f, Duration);

    // 現在の時間を新しい時間にする
    CurrentTime = NewTime;

    // タイムラインの値とイベントを更新する
    UpdateTimeline();
}

// タイムラインの現在の時間を取得する関数
float TimelineComponent::GetTime() const
{
    return CurrentTime;
}

// タイムラインの現在の方向を取得する関数
TimelineDirection TimelineComponent::GetDirection() const
{
    return CurrentDirection;
}

// タイムラインに新しいイベントを追加する関数
void TimelineComponent::AddEvent(float Time, std::function<void()> EventFunc)
{
    // 新しいイベント構造体を作る
    TimelineEvent NewEvent;

    // イベントの時間と関数を設定する
    NewEvent.Time = Time;
    NewEvent.EventFunc = EventFunc;

    // イベントをイベントの配列に追加する
    Events.push_back(NewEvent);

    // イベントを時間でソートする
    //std::sort(Events.begin(), Events.end(), { return A.Time < B.Time; });
    std::sort(Events.begin(), Events.end(), [](TimelineEvent A, TimelineEvent B) { return A.Time < B.Time; });
}

// タイムラインに新しいフロートトラックを追加する関数
void TimelineComponent::AddFloatTrack(std::string TrackName, std::vector<float> Keyframes, InterpMode InterpMode, std::function<void(float)> ValueDelegate)
{
    // 新しいフロートトラック構造体を作る
    TimelineFloatTrack NewTrack;

    // トラックの名前、キーフレーム、補間方法、値のデリゲートを設定する
    NewTrack.TrackName = TrackName;
    NewTrack.Keyframes = Keyframes;
    NewTrack.InterpMode = InterpMode;
    NewTrack.ValueDelegate = ValueDelegate;

    // トラックをフロートトラックのマップに追加する
    FloatTracks[TrackName] = NewTrack;
}

// タイムラインに新しいベクタートラックを追加する関数
void TimelineComponent::AddVectorTrack(std::string TrackName, std::vector<Vector3> Keyframes, InterpMode InterpMode, std::function<void(Vector3)> ValueDelegate)
{
    // 新しいベクタートラック構造体を作る
    TimelineVectorTrack NewTrack;

    // トラックの名前、キーフレーム、補間方法、値のデリゲートを設定する
    NewTrack.TrackName = TrackName;
    NewTrack.Keyframes = Keyframes;
    NewTrack.InterpMode = InterpMode;
    NewTrack.ValueDelegate = ValueDelegate;

    // トラックをベクタートラックのマップに追加する
    VectorTracks[TrackName] = NewTrack;
}

// タイムラインから既存のイベントを削除する関数
void TimelineComponent::RemoveEvent(float Time)
{
    // 指定した時間のイベントのインデックスを探す
    int Index = -1;
    for (int i = 0; i < Events.size(); i++)
    {
        if (Events[i].Time == Time)
        {
            Index = i;
            break;
        }
    }

    // インデックスが有効なら
    if (Index != -1)
    {
        // イベントをイベントの配列から削除する
        Events.erase(Events.begin() + Index);
    }
}

// タイムラインから既存のトラックを削除する関数
void TimelineComponent::RemoveTrack(std::string TrackName)
{
    // トラックを対応するトラックのマップから削除する
    FloatTracks.erase(TrackName);
    VectorTracks.erase(TrackName);
}

// タイムラインからすべてのイベントとトラックを削除する関数
void TimelineComponent::Clear()
{
    // イベントの配列を空にする
    Events.clear();

    // トラックのマップを空にする
    FloatTracks.clear();
    VectorTracks.clear();
}

// タイムラインの値とイベントを更新する関数
void TimelineComponent::UpdateTimeline()
{
    // 各フロートトラックについて
    for (auto& FloatTrackPair : FloatTracks)
    {
        // トラック構造体を取得する
        TimelineFloatTrack& FloatTrack = FloatTrackPair.second;

        // 値のデリゲートを取得する
        std::function<void(float)>& ValueDelegate = FloatTrack.ValueDelegate;

        // 値のデリゲートがバインドされていれば
        if (ValueDelegate)
        {
            // 現在の時間に対応する補間値を取得する
            float Value = GetInterpolatedValue(FloatTrack.Keyframes, FloatTrack.InterpMode, CurrentTime);

            // 値のデリゲートを呼ぶ
            ValueDelegate(Value);
        }
    }

    // 各ベクタートラックについて
    for (auto& VectorTrackPair : VectorTracks)
    {
        // トラック構造体を取得する
        TimelineVectorTrack& VectorTrack = VectorTrackPair.second;

        // 値のデリゲートを取得する
        std::function<void(Vector3)>& ValueDelegate = VectorTrack.ValueDelegate;

        // 値のデリゲートがバインドされていれば
        if (ValueDelegate)
        {
            // 現在の時間に対応する補間値を取得する
            Vector3 Value = GetInterpolatedValue(VectorTrack.Keyframes, VectorTrack.InterpMode, CurrentTime);

            // 値のデリゲートを呼ぶ
            ValueDelegate(Value);
        }
    }

    // イベントのインデックスを初期化する
    int EventIndex = 0;

    // イベントのインデックスがイベントの数より小さく、イベントの時間が現在の時間以下である間
    while (EventIndex < Events.size() && Events[EventIndex].Time <= CurrentTime)
    {
        // イベントの関数を取得する
        std::function<void()>& EventFunc = Events[EventIndex].EventFunc;

        // イベントの関数がバインドされていれば
        if (EventFunc)
        {
            // イベントの関数を呼ぶ
            EventFunc();
        }

        // イベントのインデックスを増やす
        EventIndex++;
    }

    // 更新イベントがあれば
    if (OnUpdate)
    {
        // 更新イベントを呼ぶ
        OnUpdate();
    }
}

// キーフレーム間で値を補間する関数
template<typename T>
T TimelineComponent::GetInterpolatedValue(std::vector<T> Keyframes, InterpMode InterpMode, float Time)
{
    // キーフレームが空なら
    if (Keyframes.empty())
    {
        // デフォルト値を返す
        return T();
    }

    // キーフレームが一つだけなら
    if (Keyframes.size() == 1)
    {
        // その値を返す
        return Keyframes[0];
    }

    // 補間するキーフレームのインデックスを探す
    int StartIndex = -1;
    int EndIndex = -1;
    for (int i = 0; i < Keyframes.size() - 1; i++)
    {
        if (Keyframes[i].Time <= Time && Keyframes[i + 1].Time >= Time)
        {
            StartIndex = i;
            EndIndex = i + 1;
            break;
        }
    }

    // インデックスが有効なら
    if (StartIndex != -1 && EndIndex != -1)
    {
        // 開始と終了のキーフレームの値と時間を取得する
        T StartValue = Keyframes[StartIndex].Value;
        T EndValue = Keyframes[EndIndex].Value;
        float StartTime = Keyframes[StartIndex].Time;
        float EndTime = Keyframes[EndIndex].Time;

        // 時間の割合を計算する
        float Alpha = (Time - StartTime) / (EndTime - StartTime);

        // 補間方法に応じて値を補間する
        switch (InterpMode)
        {
        case InterpMode::Linear:
            return Math::Lerp(StartValue, EndValue, Alpha);
#if 0
        case InterpMode::Constant:
            return Math:: ? ? ? ? ? (StartValue, EndValue, Alpha, 2.0f);
        case InterpMode::Cubic:
            return Math:: ? ? ? ? ? (StartValue, EndValue, Alpha, 2.0f);
#endif
        default:
            return T();
        }
    }
    else
    {
        // インデックスが無効なら、最初または最後のキーフレームの値を返す
        if (Time <= Keyframes[0].Time)
        {
            return Keyframes[0].Value;
        }
        else
        {
            return Keyframes.back().Value;
        }
    }
}
